#define LOCSTRING_COPY_CTOR
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "LocString.h"

#include "CClientOptions.h"
#include "CTlkTable.h"

extern CTlkTable *g_tlkTable;
extern CClientOptions *g_ClientOptions;

static __forceinline bool LookupText(CTlkTable *table, unsigned id, unsigned char flag, ECBase::ECString *text)
{
    table->unk1C = flag;
    return table->GetString(id, text, 0);
}

// FUNCTION: 0x00401C90
LocString::~LocString()
{
}

// FUNCTION: 0x00401E90
LocString &LocString::operator=(const LocString &other)
{
    resolved = other.resolved;
    stringId = other.stringId;
    text = other.text;
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
    return *this;
}

// From src/Core/0x004D1B80_LocString_Reset.cpp
// FUNCTION: 0x004D1B80
void LocString::Reset()
{
    stringId = 0xffffffff;
    text.Assign(L"");
    resolved = 0;
    tlkFlag = 0;
    hasText = 0;
    isLiteral = 0;
}

// From src/Core/0x004D1BB0_LocString_SetText.cpp
// FUNCTION: 0x004D1BB0
void LocString::SetText(const ECBase::ECString &text)
{
    this->text = text;
    resolved = 1;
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
LocString &LocString::AssignText(const ECBase::ECString &text)
{
    Reset();
    SetText(text);
    return *this;
}

// From src/Core/0x004D1C50_LocString_SetStringId.cpp
// FUNCTION: 0x004D1C50
void *LocString::SetStringId(unsigned int stringId)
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
LocString::LocString(const wchar_t *s)
{
    AssignText(ECBase::ECString(s));
}

// From src/Core/0x004D1D50_LocString_Resolve.cpp
// FUNCTION: 0x004D1D50
void LocString::Resolve()
{
    ECBase::ECString s;
    if (g_tlkTable != 0)
    {

        if (LookupText(g_tlkTable, stringId, tlkFlag, &s))
        {
            text = s;
            if (g_ClientOptions != 0 && g_ClientOptions->debugOptions.showLocStringIDs.Get() && (int)stringId != -1 &&
                stringId != 0 && text.size() != 0)
            {
                ECBase::ECString copy(text);
                const wchar_t *p = copy.c_str();
                ECBase::ECString::Format(&text, L"{%u - %ls}", stringId, p);
            }
            resolved = 1;
            hasText = 1;
            return;
        }
    }
    text.Assign(L"");
    resolved = 0;
    hasText = 0;
}

// From src/Core/0x004D1E90_LocString_EnsureResolved.cpp
// FUNCTION: 0x004D1E90
unsigned char LocString::EnsureResolved()
{
    if (resolved == 0)
    {
        Resolve();
    }
    return hasText;
}

// FUNCTION: 0x004D1EB0
ECBase::ECString *LocString::GetText()
{
    if (!resolved)
    {
        Resolve();
    }
    return &text;
}

// From src/Core/0x004D1ED0_LocString_HasText.cpp
// FUNCTION: 0x004D1ED0
int LocString::HasText()
{
    if (EnsureResolved())
    {
        if (GetText()->size() != 0)
        {
            return 1;
        }
    }
    return 0;
}

// From src/Core/0x004D1F00_LocString_operator.cpp
// FUNCTION: 0x004D1F00
bool LocString::operator==(LocString &other)
{
    if (other.stringId == 0xffffffff || isLiteral || other.isLiteral)
    {
        if (other.tlkFlag == tlkFlag)
        {
            if (other.GetText()->operator==(*GetText()))
                return true;
        }
    }
    else if (other.stringId == stringId && other.tlkFlag == tlkFlag)
    {
        return true;
    }
    return false;
}

// From src/Core/0x004D1F60_LocString_operator.cpp
// FUNCTION: 0x004D1F60
bool LocString::operator!=(const LocString &other) const
{
    return !(*this == other);
}

// FUNCTION: 0x005D40D0
LocString::LocString(const LocString &other) : resolved(other.resolved), stringId(other.stringId), text(other.text)
{
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
}
