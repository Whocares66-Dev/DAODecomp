#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class String {
public:
    ECBase::ECString ToLowerAscii();
};

extern CRules* g_rules;

class CCItem {
public:
    unsigned int GetStatColumnHash(int statId);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x007530A0
unsigned int CCItem::GetStatColumnHash(int statId)
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x6d);
    unsigned int result = 0;
    if (table != 0) {
        ECBase::ECString s;
        table->GetStringByRowId(statId, 0xb49ca166, &s);
        result = ((String*)&s)->ToLowerAscii().Crc32();
    }
    return result;
}
