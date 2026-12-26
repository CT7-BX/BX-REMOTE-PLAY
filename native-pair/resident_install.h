#ifndef BX_RESIDENT_INSTALL_H
#define BX_RESIDENT_INSTALL_H
/* Copy the bundled resident ELF and register only this service in GoldHEN
 * AutoRun. Called only after explicit TRIANGLE opt-in in the PS4 dashboard.
 * Existing payloads.ini entries are preserved; the rewrite is atomic.
 * The service starts on the next GoldHEN load. Return 1 on success.
 */
int bx_resident_prepare(void);
#endif
