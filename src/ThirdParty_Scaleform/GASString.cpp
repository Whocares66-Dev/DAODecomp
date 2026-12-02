// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"
#include "gfx/GFxASString.h"

#pragma inline_depth(0)
bool GASStringsDiffer(const GASString &first, const GASString &second)
{
    return first.operator!=(second);
}
#pragma inline_depth()

// FUNCTION: 0x0091F920 GASString::operator==
extern bool (GASString::*const CompareActionString)(const char *) const = &GASString::operator==;

// FUNCTION: 0x0091F970 GASString::AssignNode
extern void (GASString::*const AssignActionStringNode)(GASStringNode *) = &GASString::AssignNode;

// FUNCTION: 0x00929AF0 GASString::CompareBuiltIn_CaseCheck
extern bool (GASString::*const CompareActionBuiltin)(const GASString &,
                                                     bool) const = &GASString::CompareBuiltIn_CaseCheck;

// FUNCTION: 0x0092F920 GASString::operator<
extern bool (GASString::*const EmitActionStringLess)(const GASString &) const = &GASString::operator<;

// FUNCTION: 0x0092F970 GASString::operator>
extern bool (GASString::*const EmitActionStringGreater)(const GASString &) const = &GASString::operator>;

// FUNCTION: 0x0092F9C0 GASString::CompareBuiltIn_CaseInsensitive
extern bool (GASString::*const CompareActionBuiltinInsensitive)(const GASString &) const =
    &GASString::CompareBuiltIn_CaseInsensitive;

// FUNCTION: 0x0097FCF0
UInt GASString::GetLength() const
{
    UInt bytes = pNode->Size;
    if (pNode->HashFlags & 0x08000000)
        return bytes;

    UInt length = GUTF8Util::GetLength(pNode->pData, bytes);
    if (length != bytes)
        return length;
    GASStringNode *node = pNode;
    node->HashFlags |= 0x08000000;
    return length;
}

// FUNCTION: 0x00980650
GASString GASString::AppendChar(UInt32 ch)
{
    char bytes[8];
    SPInt length = 0;
    GUTF8Util::EncodeChar(bytes, &length, ch);
    GASStringNode *node = pNode;
    GASStringManager *manager = node->pManager;
    return GASString(manager->CreateStringNode(node->pData, node->Size, bytes, length));
}

// FUNCTION: 0x009806C0
GASString GASString::Substring(int first, int last) const
{
    if (first == last)
        return GetManager()->CreateEmptyString();

    int index = 0;
    const char *position = ToCStr();
    const char *begin = position;
    const char *end = position;
    do
    {
        if (index == first)
            begin = position;
        UInt32 ch = GUTF8Util::DecodeNextChar(&position);
        ++index;
        if (index == last)
        {
            end = position;
            break;
        }
        if (!ch)
        {
            if (index < last)
                end = position;
            break;
        }
    } while (true);
    if (end < begin)
        end = begin;

    return GetManager()->CreateString(begin, end - begin);
}

// FUNCTION: 0x00980830
GASString GASString::operator+(const char *suffix) const
{
    size_t length = strlen(suffix);
    GASStringNode *node = pNode;
    GASStringManager *manager = node->pManager;
    return GASString(manager->CreateStringNode(node->pData, node->Size, suffix, length));
}

// FUNCTION: 0x00980B30
GASString GASString::ToLower() const
{
    ResolveLowercase();
    GASStringNode *lower = pNode->pLower;
    return GASString(lower ? lower : GetManager()->GetEmptyStringNode());
}

// FUNCTION: 0x00980CF0 GASString::operator!=

// FUNCTION: 0x0097FD20
UInt32 GASString::GetCharAt(UInt index) const
{
    GASStringNode *node = pNode;
    if (node->HashFlags & 0x08000000)
        return node->pData[index];
    SInt remaining = (SInt)index;
    const char *position = node->pData;
    UInt32 ch;
    do
    {
        ch = GUTF8Util::DecodeNextChar(&position);
        --remaining;
        if (!ch)
            return 0;
    } while (remaining >= 0);
    return ch;
}

// FUNCTION: 0x00980750
GASString GASString::ToUpper() const
{
    GFxString upper = GFxString(pNode->pData).ToUpper();
    GASStringManager *manager = pNode->pManager;
    return GASString(manager->CreateStringNode(upper.ToCStr(), upper.GetSize()));
}

// FUNCTION: 0x00980870
GASString GASString::operator+(const GASString &str) const
{
    GASStringNode *node = pNode;
    GASStringManager *manager = node->pManager;
    return GASString(manager->CreateStringNode(node->pData, node->Size, str.pNode->pData, str.pNode->Size));
}
