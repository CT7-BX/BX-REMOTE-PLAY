/* Explicitly opt-in installation of the BX resident service.
 * The user presses TRIANGLE in the PS4 dashboard before this runs.
 * Preserve every unrelated GoldHEN AutoRun entry and replace payloads.ini
 * atomically so a power loss cannot leave a truncated configuration.
 */
#include "resident_install.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define SOURCE "/app0/bx-remote-service.elf"
#define TARGET "/data/payloads/bx-remote-service.elf"
#define TEMP "/data/payloads/bx-remote-service.elf.tmp"
#define ENABLED "/data/bx-remote-service.enabled"
#define STOP "/data/bx-remote-service.stop"
#define VERSION_FILE "/data/bx-remote-service.version"
#define AUTORUN_FILE "/data/GoldHEN/payloads.ini"
#define AUTORUN_TEMP "/data/GoldHEN/payloads.ini.bxremote.tmp"
#define AUTORUN_SECTION "[AutoRun]"
#define AUTORUN_ENTRY "/data/payloads/bx-remote-service.elf = 1"
#define RESIDENT_VERSION "0.26\n"
#define LIMIT (8u * 1024u * 1024u)

static int is_section(const char *line) {
    while (*line == ' ' || *line == '\t') ++line;
    return line[0] == '[';
}

static int is_autorun_header(const char *line) {
    while (*line == ' ' || *line == '\t') ++line;
    return strncmp(line, AUTORUN_SECTION, sizeof(AUTORUN_SECTION) - 1) == 0
        && (line[sizeof(AUTORUN_SECTION) - 1] == ']' ||
            line[sizeof(AUTORUN_SECTION) - 1] == '\r' ||
            line[sizeof(AUTORUN_SECTION) - 1] == '\n' ||
            line[sizeof(AUTORUN_SECTION) - 1] == '\0');
}

static int is_our_entry(const char *line) {
    const size_t n = sizeof("/data/payloads/bx-remote-service.elf") - 1;
    while (*line == ' ' || *line == '\t') ++line;
    return strncmp(line, AUTORUN_ENTRY, n) == 0 &&
        (line[n] == ' ' || line[n] == '\t' || line[n] == '=');
}

static int write_autorun_entry(FILE *out) {
    return fprintf(out, "%s\n", AUTORUN_ENTRY) > 0;
}

/* Add or enable exactly our own AutoRun entry. All other sections and lines
 * are copied unchanged. Returns 1 only after the atomic rename succeeds.
 */
static int enable_autorun(void) {
    FILE *in = NULL, *out = NULL;
    char line[1024];
    int in_autorun = 0, section_seen = 0, entry_written = 0;
    int result = -1;
    struct stat st;

    if (stat("/data/GoldHEN", &st) != 0 || !S_ISDIR(st.st_mode))
        return -20;

    in = fopen(AUTORUN_FILE, "rb");
    if (!in && errno != ENOENT) return -21;
    out = fopen(AUTORUN_TEMP, "wb");
    if (!out) { if (in) fclose(in); return -22; }

    if (in) {
        while (fgets(line, sizeof(line), in)) {
            if (!strchr(line, '\n') && !feof(in)) { result = -23; goto done; }
            if (is_section(line)) {
                if (in_autorun && !entry_written) {
                    if (!write_autorun_entry(out)) { result = -24; goto done; }
                    entry_written = 1;
                }
                in_autorun = is_autorun_header(line);
                if (in_autorun) section_seen = 1;
                if (fputs(line, out) == EOF) { result = -25; goto done; }
                continue;
            }
            if (in_autorun && is_our_entry(line)) {
                if (!entry_written && !write_autorun_entry(out)) {
                    result = -26; goto done;
                }
                entry_written = 1;
                continue;
            }
            if (fputs(line, out) == EOF) { result = -27; goto done; }
        }
        if (ferror(in)) { result = -28; goto done; }
    }

    if (in_autorun && !entry_written) {
        if (!write_autorun_entry(out)) { result = -29; goto done; }
        entry_written = 1;
    }
    if (!section_seen) {
        if (fputs("\n" AUTORUN_SECTION "\n", out) == EOF ||
            !write_autorun_entry(out)) { result = -30; goto done; }
    }
    if (fflush(out) != 0) { result = -31; goto done; }
    if (fclose(out) != 0) { out = NULL; result = -32; goto done; }
    out = NULL;
    if (in) { fclose(in); in = NULL; }
    if (rename(AUTORUN_TEMP, AUTORUN_FILE) != 0) { result = -33; goto done; }
    result = 1;

done:
    if (in) fclose(in);
    if (out) fclose(out);
    if (result != 1) remove(AUTORUN_TEMP);
    return result;
}

int bx_resident_prepare(void) {
    unsigned char bytes[4096];
    unsigned char magic[4];
    FILE *input = NULL, *output = NULL, *flag = NULL, *version = NULL;
    unsigned long total = 0;
    size_t n;
    int result = -1;

    input = fopen(SOURCE, "rb");
    if (!input) return -1;
    if (fread(magic, 1, sizeof(magic), input) != sizeof(magic) ||
        memcmp(magic, "\x7f" "ELF", 4) != 0) { result = -2; goto done; }
    rewind(input);
    if (mkdir("/data/payloads", 0755) != 0) {
        struct stat dir;
        if (stat("/data/payloads", &dir) != 0 || !S_ISDIR(dir.st_mode)) {
            result = -3; goto done;
        }
    }
    output = fopen(TEMP, "wb");
    if (!output) { result = -4; goto done; }
    while ((n = fread(bytes, 1, sizeof(bytes), input)) > 0) {
        if (total + n > LIMIT) { result = -5; goto done; }
        if (fwrite(bytes, 1, n, output) != n) { result = -6; goto done; }
        total += n;
    }
    if (ferror(input) || total < 4096) { result = -7; goto done; }
    if (fflush(output) != 0) { result = -8; goto done; }
    if (fclose(output) != 0) { output = NULL; result = -9; goto done; }
    output = NULL;
    if (rename(TEMP, TARGET) != 0) { result = -10; goto done; }

    /* Register only this payload. The atomic rewrite keeps every other
     * GoldHEN AutoRun item intact. A failed registration is reported clearly.
     */
    result = enable_autorun();
    if (result != 1) goto done;

    flag = fopen(ENABLED, "wb");
    if (!flag) { result = -34; goto done; }
    if (fwrite("enabled_by_owner=1\nautorun=1\n", 1, sizeof("enabled_by_owner=1\nautorun=1\n") - 1, flag) != sizeof("enabled_by_owner=1\nautorun=1\n") - 1) {
        result = -35; goto done;
    }
    if (fclose(flag) != 0) { flag = NULL; result = -36; goto done; }
    flag = NULL;
    remove(STOP);

    version = fopen(VERSION_FILE, "wb");
    if (!version) { result = -37; goto done; }
    if (fwrite(RESIDENT_VERSION, 1, sizeof(RESIDENT_VERSION) - 1, version)
        != sizeof(RESIDENT_VERSION) - 1) { result = -38; goto done; }
    if (fclose(version) != 0) { version = NULL; result = -39; goto done; }
    version = NULL;
    result = 1;

done:
    if (flag) fclose(flag);
    if (version) fclose(version);
    if (output) fclose(output);
    if (input) fclose(input);
    memset(bytes, 0, sizeof(bytes));
    if (result != 1) remove(TEMP);
    return result;
}
