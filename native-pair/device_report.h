#ifndef BX_DEVICE_REPORT_H
#define BX_DEVICE_REPORT_H

/* Writes a privacy-safe local snapshot. Values must be status labels, never secrets. */
int bx_device_report_write(const char *path,
                           const char *app_version,
                           const char *config_status,
                           const char *network_status,
                           const char *pairing_status);

#endif
