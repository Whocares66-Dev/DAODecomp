#include "ECBase/ECString.h"

#include "AIMaster.h"

// FUNCTION: 0x006705F0
void AIMaster::AppendCommaText(const wchar_t* text)
{
    if (recordScriptNames != 0) {
        scriptNames = (scriptNames + text) + L',';
    }
}
