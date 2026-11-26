#include <LocString.h>
#include "ECBase/ECString.h"
#include "LocString.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include <vector>
#include "CTlkTable.h"
#include "Stub.h"

namespace ECBase
{

}

#define LOCSTRING_ASSIGN

class CClientOptions
{
public:
    int pad0[0x674 / 4];
    Stub stub674;
};

__forceinline bool lookup(CTlkTable* table, unsigned id, unsigned char flag, ECBase::ECString* s)
{
    table->unk1C = flag;
    return table->GetString(id, s, 0);
}
extern CTlkTable* g_tlkTable;
extern CClientOptions* g_ClientOptions;

// From src/Core/0x004D1BB0_LocString_SetText.cpp
// FUNCTION: 0x004D1BB0
void LocString::SetText(const ECBase::ECString& text)
{
    this->text = text;
    unk0 = 1;
    hasText = 1;
    isLiteral = 1;
}

// From src/Core/0x004D1BD0_LocString_LocString.cpp
// FUNCTION: 0x004D1BD0
LocString::LocString()
{
    Reset();
}

// From src/Core/0x004D1C30_LocString_AssignText.cpp
// FUNCTION: 0x004D1C30
LocString& LocString::AssignText(const ECBase::ECString& text)
{
    Reset();
    SetText(text);
    return *this;
}

// From src/Core/0x004D1C50_LocString_SetStringId.cpp
// FUNCTION: 0x004D1C50
void* LocString::SetStringId(unsigned int stringId)
{
    Reset();
    this->stringId = stringId;
    return this;
}

// From src/Core/0x004D1C70_LocString_LocString.cpp
// FUNCTION: 0x004D1C70
LocString::LocString(unsigned int stringId)
{
    SetStringId(stringId);
}

// From src/Core/0x004D1CD0_LocString_LocString.cpp
// FUNCTION: 0x004D1CD0
LocString::LocString(const wchar_t* s)
{
    AssignText(ECBase::ECString(s));
}

// From src/Core/0x004D1E90_LocString_EnsureResolved.cpp
// FUNCTION: 0x004D1E90
unsigned char LocString::EnsureResolved()
{
    if (unk0 == 0) {
        Resolve();
    }
    return hasText;
}

// From src/Core/0x004D1ED0_LocString_HasText.cpp
// FUNCTION: 0x004D1ED0
int LocString::HasText()
{
    if (EnsureResolved()) {
        if (*(int*)((char*)GetText() + 0x14) != 0) {
            return 1;
        }
    }
    return 0;
}

// From src/Core/0x004D1F00_LocString_operator.cpp
// FUNCTION: 0x004D1F00
bool LocString::operator==(LocString& other)
{
    if (other.stringId == 0xffffffff || isLiteral || other.isLiteral) {
        if (other.tlkFlag == tlkFlag) {
            if (((ECBase::ECString*)other.GetText())->operator==(*(ECBase::ECString*)GetText()))
                return true;
        }
    } else if (other.stringId == stringId && other.tlkFlag == tlkFlag) {
        return true;
    }
    return false;
}

// From src/Core/0x004D1F60_LocString_operator.cpp
// FUNCTION: 0x004D1F60
bool LocString::operator!=(const LocString& other) const
{
    return !(*this == other);
}

// From src/Core/0x004D1B80_LocString_Reset.cpp
// FUNCTION: 0x004D1B80
void LocString::Reset()
{
    unk04 = -1;
    text.Assign(L"");
    unk0 = 0;
    b24 = 0;
    b25 = 0;
    b26 = 0;
}

// From src/Core/0x004D1D50_LocString_Resolve.cpp
// FUNCTION: 0x004D1D50
void LocString::Resolve()
{
    ECBase::ECString s;
    if (g_tlkTable != 0) {

        if (lookup(g_tlkTable, stringId, tlkFlag, &s)) {
            text = s;
            if (g_ClientOptions != 0 && g_ClientOptions->stub674.GetByte_0xC() != 0 && (int)stringId != -1
                && stringId != 0 && text.size() != 0) {
                ECBase::ECString copy(text);
                const wchar_t* p = copy.c_str();
                ECBase::ECString::Format(&text, L"{%u - %ls}", stringId, p);
            }
            resolved = 1;
            hasText = 1;
            return;
        }
    }
    ((ECBase::ECString*)&text)->Assign(L"");
    resolved = 0;
    hasText = 0;
}
