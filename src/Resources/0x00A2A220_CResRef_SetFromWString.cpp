#include <string.h>
#include "CResRef.h"
int __cdecl tolower(int c);

// the string's fields as this function reads them (inline basic_string access); ECString is not usable here: its
// operator[] adds the invalid-parameter check and c_str() is out of line
class WString {
public:
    int unk0;
    union {
        unsigned short* ptr;
        unsigned short buf[8];
    };
    int length;
    unsigned capacity;
};

// FUNCTION: 0x00A2A220
CResRef CResRef::SetFromWString(const ECBase::ECString& name) {
    const WString* ws = (const WString*)&name;
    unsigned len = ws->length;
    memset(((ResRef*)this)->name, 0, 32);
    if (len > 0) {
        unsigned i = 0;
        for (;;) {
            unsigned lim = len > 0x20 ? 0x20 : len;
            if (i >= lim) {
                break;
            }
            unsigned short c;
            if (i <= (unsigned)ws->length) {
                const unsigned short* data = ws->capacity >= 8 ? ws->ptr : ws->buf;
                c = data[i];
            } else {
                c = 0;
            }
            int t = tolower((char)c);
            ((ResRef*)this)->name[i] = (char)t;
            ++i;
        }
    }
    return *this;
}
