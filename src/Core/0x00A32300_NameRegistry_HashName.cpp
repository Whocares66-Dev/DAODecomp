#include <wchar.h>

namespace NameRegistry {
class NameRegistry {
public:
    int pad0[1020];
    unsigned* hashTable;   // +0xff0
    unsigned HashName(unsigned short* name);
};
}

// FUNCTION: 0x00A32300
unsigned NameRegistry::NameRegistry::HashName(unsigned short* name) {
    unsigned* table = hashTable;
    if (table != 0 && name != 0) {
        unsigned h = 0;
        unsigned len = (unsigned)wcslen((const wchar_t*)name);
        unsigned i = 0;
        if (len != 0) {
            do {
                h = (table[name[i]] ^ h) + 0x200 + i;
                ++i;
            } while (i < len);
        }
        return h;
    }
    return 0;
}
