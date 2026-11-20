#include <stddef.h>
extern unsigned char DAT_00400000[];
// FUNCTION: 0x008E2E03
int check_managed_app() {
    if (*(unsigned short*)DAT_00400000 == 0x5a4d) {
        unsigned int nt = *(unsigned int*)(DAT_00400000 + 0x3c);
        unsigned int base = (unsigned int)(size_t)DAT_00400000;
        if (*(unsigned int*)(base + nt) == 0x4550 &&
            *(unsigned short*)(base + nt + 0x18) == 0x10b &&
            *(unsigned int*)(base + nt + 0x74) > 0xe)
            return *(unsigned int*)(base + nt + 0xe8) != 0;
    }
    return 0;
}
