#include "ECBase/ECString.h"

class ScriptVariableTable {
public:
    ECBase::ECString ForScript_GetLocalString(const void* key);
};

static __forceinline bool IsSetAndNotNone(ECBase::ECString& s)
{
    return s.size() != 0 && !s.EqualsNoCase("none");
}

class CCPlaceable {
public:
    char pad0[0x638];
    unsigned char baseType;
    bool HasLosMask();
};

// FUNCTION: 0x0074D250
bool CCPlaceable::HasLosMask()
{
    bool r;
    if (baseType == 1) {
        ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2e0);
        if (sb != 0) {
            int key[2];
            key[0] = 0;
            key[1] = 0xc;
            {
                ECBase::ECString s = sb->ForScript_GetLocalString(key);
                r = IsSetAndNotNone(s);
            }
            if (r)
                return true;
        }
    }
    return false;
}
