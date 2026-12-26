#include "../device_report.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char buffer[1024] = {0};
    FILE *file;
    assert(bx_device_report_write("/tmp/bx-device-report-test.txt",
        "0.26", "valid", "ready", "pending") == 1);
    file = fopen("/tmp/bx-device-report-test.txt", "r");
    assert(file);
    assert(fread(buffer, 1, sizeof(buffer)-1, file) > 0);
    fclose(file);
    assert(strstr(buffer, "app_version=0.26"));
    assert(strstr(buffer, "network_status=ready"));
    assert(strstr(buffer, "remote_play_key=not_collected"));
    assert(strstr(buffer, "private_credentials=excluded"));
    assert(bx_device_report_write("/tmp/bx-device-report-test.txt",
        "0.26", "valid\nsecret=abc", "ready", "pending") == 0);
    remove("/tmp/bx-device-report-test.txt");
    return 0;
}
