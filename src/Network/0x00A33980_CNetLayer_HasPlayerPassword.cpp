#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Adapter for the out-of-line narrow constructor and string destructor.
// Storage follows the verified string layout, as in CClientOptions callers.
class StringTemporary {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    void FUN_004C4140(const char* text);
    void FUN_004C0DB0();
public:
    __forceinline StringTemporary(const char* text) { FUN_004C4140(text); }
    __forceinline ~StringTemporary() { FUN_004C0DB0(); }
    __forceinline ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};

class CNetLayer {
public:
    int HasPlayerPassword();
private:
    int pad0[0x43134 / 4];
    ECBase::ECString playerPassword;
};

// FUNCTION: 0x00A33980
int CNetLayer::HasPlayerPassword()
{
    bool r;
    {
        StringTemporary s("");
        r = playerPassword.operator!=(s.value());
    }
    return r != false;
}


