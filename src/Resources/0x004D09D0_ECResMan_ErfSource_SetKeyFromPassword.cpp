#include <string.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace ECBase {

}

class WString;

class MD5 {
public:
    void HashString(WString* s, unsigned char* out);
    int pad0[0xa8 / 4];
};

namespace ECResMan {

class ErfSource {
public:
    bool SetKeyFromPassword(void* password);
    char pad0[0x98];
    unsigned char keyCheck[16];
    int unkA8;
    int unkAC;
    int key[2];
};

}

// FUNCTION: 0x004D09D0
bool ECResMan::ErfSource::SetKeyFromPassword(void* password)
{
    MD5 md5;
    char local[16];
    memset(local, 0, 16);
    if (((int*)password)[5] != 0) {
        md5.HashString((WString*)password, (unsigned char*)local);
    }
    bool result = true;
    int i = 0;
    do {
        unsigned char c = ((unsigned char*)local)[i];
        if (c != keyCheck[i])
            goto fail;
        i = i + 1;
    } while (i < 16);
    if (unkA8 != 0) {
        unsigned long long v = ((ECBase::ECString*)password)->ToInt64();
        key[0] = (int)v;
        key[1] = (int)(v >> 32);
        if (v != 0) {
            result = true;
        } else {
fail:
            result = false;
        }
    }
    return result;
}
