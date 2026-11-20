#include <string.h>
#include <intrin.h>
struct Entry { int unk0; const char* unk4; };
struct Context {
    char pad0[0x18];
    Entry** unk18;
    Entry** unk1C;
    Entry* FUN_008CE7E0(const char* name);
};
// Searches entries for a matching name, ignoring an optional leading hash.
// FUNCTION: 0x008CE7E0
Entry* Context::FUN_008CE7E0(const char* name) {
    Entry* result = 0;
    unsigned i = 0;
    if (i < (unsigned)(unk1C - unk18)) {
        Entry** p = (Entry** volatile&)unk18;
        do {
            const char* s = name;
            Entry* entry = *p;
            if (s && entry->unk4) {
                if (*s == '#') ++s;
                if (strcmp(s, entry->unk4) == 0) {
                    result = entry;
                    break;
                }
            }
            _ReadWriteBarrier();
            ++i;
            ++p;
        } while (i < (unsigned)(unk1C - unk18));
    }
    return result;
}
