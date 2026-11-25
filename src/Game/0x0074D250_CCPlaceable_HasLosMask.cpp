#include "ScriptVariableTable.h"
#include "CCPlaceable.h"
#include "ECBase/ECString.h"



static __forceinline bool IsSetAndNotNone(ECBase::ECString& s)
{
    return s.size() != 0 && !s.EqualsNoCase("none");
}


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
                ECBase::ECString s = sb->ForScript_GetLocalString((const ScriptVariableKey *)key);
                r = IsSetAndNotNone(s);
            }
            if (r)
                return true;
        }
    }
    return false;
}
