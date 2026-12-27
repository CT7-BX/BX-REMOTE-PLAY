#include "../qrcodegen.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    static const char url[] =
        "https://ct7-bx.github.io/BX-REMOTE-PLAY/remote/?pair=12345678";
    uint8_t temp[qrcodegen_BUFFER_LEN_MAX];
    uint8_t qr[qrcodegen_BUFFER_LEN_MAX];
    int size;
    assert(qrcodegen_encodeText(url, temp, qr, qrcodegen_Ecc_LOW,
        1, 10, qrcodegen_Mask_AUTO, false));
    size = qrcodegen_getSize(qr);
    assert(size >= 21 && size <= 57);
    /* Finder-pattern corners must be dark and their immediate centers dark. */
    assert(qrcodegen_getModule(qr, 0, 0));
    assert(qrcodegen_getModule(qr, size - 1, 0));
    assert(qrcodegen_getModule(qr, 0, size - 1));
    assert(qrcodegen_getModule(qr, 3, 3));
    assert(strlen(url) < 120);
    puts("BX native pairing QR encoder: OK");
    return 0;
}
