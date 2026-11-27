// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00423400.h"
#include "DirtySDK/TagField.h"

namespace Fesl
{

struct FeslStatEntryOut {
    FeslUnknown_00423400::Stat* p;
};

// FUNCTION: 0x004232B0
static bool FUN_004232B0(FeslUnknown_0041F960* owner, const char* prefix, volatile FeslStatEntryOut outParam)
{
    FeslUnknown_00423400::Stat* out = outParam.p;
    char fieldName[0x40];
    char keyBuf[0x40];
    char textBuf[0x100];

    sprintf(fieldName, "%skey", prefix);
    unsigned char* v = owner->FUN_0041FC40(fieldName);
    bool ok = false;
    if (v) {
        DirtySDK::TagFieldGetString(v, (unsigned char*)keyBuf, 0x40, (unsigned char*)"");
        ok = true;
    }
    if (!ok)
        return false;
    strncpy(out->key, keyBuf, 0x40);

    sprintf(fieldName, "%svalue", prefix);
    const char* valStr = (const char*)owner->FUN_0041FC40(fieldName);
    float val;
    if (valStr)
        val = (float)atof(valStr);
    else
        val = 0.0f;
    out->value = val;

    sprintf(fieldName, "%stext", prefix);
    v = owner->FUN_0041FC40(fieldName);
    if (v)
        DirtySDK::TagFieldGetString(v, (unsigned char*)textBuf, 0xFF, (unsigned char*)"");
    else
        textBuf[0] = '\0';
    strncpy(out->text, textBuf, 0xFF);
    return true;
}

// FUNCTION: 0x00423400
bool FeslUnknown_00423400::FUN_00423400(unsigned int index, Stat* out)
{
    char prefix[0x40];
    out->value = 0.0f;
    out->key[0] = '\0';
    out->text[0] = '\0';
    if (index >= count)
        return false;
    sprintf(prefix, "stats.%d.", index);
    FeslStatEntryOut outArg = { out };
    return FUN_004232B0(owner, prefix, outArg);
}

} // namespace Fesl
