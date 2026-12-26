#include "device_report.h"
#include <stdio.h>
#include <string.h>

static int safe_label(const char *value) {
    size_t i;
    if (!value || !*value || strlen(value) > 40) return 0;
    for (i = 0; value[i]; ++i) {
        const char c = value[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-'))
            return 0;
    }
    return 1;
}

int bx_device_report_write(const char *path,
                           const char *app_version,
                           const char *config_status,
                           const char *network_status,
                           const char *pairing_status) {
    FILE *file;
    if (!path || !*path || !safe_label(app_version) ||
        !safe_label(config_status) || !safe_label(network_status) ||
        !safe_label(pairing_status)) return 0;

    file = fopen(path, "w");
    if (!file) return 0;
    fprintf(file, "BX-REMOTE-PLAY device diagnostic\n");
    fprintf(file, "app_version=%s\n", app_version);
    fprintf(file, "config_status=%s\n", config_status);
    fprintf(file, "network_status=%s\n", network_status);
    fprintf(file, "pairing_status=%s\n", pairing_status);
    fprintf(file, "firmware_status=not_read_by_this_build\n");
    fprintf(file, "remote_play_key=not_collected\n");
    fprintf(file, "private_credentials=excluded\n");
    fprintf(file, "streaming=not_implemented\n");
    fclose(file);
    return 1;
}
