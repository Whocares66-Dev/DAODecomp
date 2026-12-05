// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxLog.h"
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

// FUNCTION: 0x0097FCD0
UInt32 GASString::HashFunction(const char *charArg, size_t lengthArg)
{
    UInt32 hashed = (UInt32)GFxString::BernsteinHashFunctionCIS(charArg, lengthArg);
    return hashed & Flag_HashMask;
}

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

// FUNCTION: 0x0097FD20
UInt32 GASString::GetCharAt(UInt index) const
{
    GASStringNode *node = pNode;
    if (node->HashFlags & 0x08000000)
        return node->pData[index];
    SPInt i = (SPInt)index;
    const char *buf = node->pData;
    UInt32 c;
    do
    {
        c = GUTF8Util::DecodeNextChar(&buf);
        i--;
        if (!c)
            return 0;
    } while (i >= 0);
    return c;
}

// FUNCTION: 0x0097FD70
void GASStringManager::AllocateStringNodes()
{
    StringNodePage *page = (StringNodePage *)GALLOC(sizeof(StringNodePage));
    if (page == 0)
        return;

    page->pNext = pStringNodePages;
    pStringNodePages = page;
    for (UInt k = 0; k < StringNodePage::StringNodeCount; k++)
    {
        GASStringNode *fresh = page->Nodes + k;
        fresh->pData = 0;
        fresh->pManager = this;
        fresh->pNextAlloc = pFreeStringNodes;
        pFreeStringNodes = fresh;
    }
}

// FUNCTION: 0x0097FDB0
void GASStringManager::AllocateTextBuffers()
{
    void *raw = GALLOC(sizeof(TextPage) + 8);
    TextPage *page = (TextPage *)(((UPInt)raw + 7) & ~(UPInt)7);
    if (page != 0)
    {
        page->pMem = raw;
        page->pNext = pTextBufferPages;
        pTextBufferPages = page;
        for (UInt k = 0; k < TextPage::BuffCount; k++)
        {
            TextPage::Entry *slot = &page->Entries[k];
            slot->pNextAlloc = pFreeTextBuffers;
            pFreeTextBuffers = slot;
        }
    }
}

// FUNCTION: 0x0097FE10
char *GASStringManager::AllocTextBuffer(size_t lengthArg)
{
    if (lengthArg < TextPage::BuffSize)
    {
        if (pFreeTextBuffers == 0)
            AllocateTextBuffers();
        char *out = 0;
        TextPage::Entry *head = pFreeTextBuffers;
        if (head != 0)
        {
            out = head->Buff;
            pFreeTextBuffers = head->pNextAlloc;
        }
        return out;
    }
    return (char *)GALLOC(lengthArg + 1);
}

// FUNCTION: 0x0097FE50
void GASStringManager::FreeTextBuffer(char *bufferArg, size_t lengthArg)
{
    if (lengthArg < TextPage::BuffSize)
    {
        TextPage::Entry *slot = (TextPage::Entry *)(bufferArg - offsetof(TextPage::Entry, Buff));
        slot->pNextAlloc = pFreeTextBuffers;
        pFreeTextBuffers = slot;
        return;
    }
    GFREE(bufferArg);
}

// FUNCTION: 0x0097FE70
char *GASStringManager::AllocTextBuffer(const char *bufferArg, size_t lengthArg)
{
    char *dest = AllocTextBuffer(lengthArg);
    if (dest != 0)
    {
        memcpy(dest, bufferArg, lengthArg);
        dest[lengthArg] = 0;
    }
    return dest;
}

// FUNCTION: 0x0097FEA0
bool operator==(GASStringNode *nodeArg, const GASStringKey &strArg)
{
    if (nodeArg->Size != strArg.Length)
        return false;
    return strncmp(nodeArg->pData, strArg.pStr, strArg.Length) == 0;
}

bool operator==(GASStringNode *node, const GASStringKey &key);

// FUNCTION: 0x0097FED0 std::ghash_set<GASStringKey>::find_index_core
template ptrdiff_t GASStringNodeHash::base_class::find_index_core<GASStringKey>(const GASStringKey &, size_t) const;

// FUNCTION: 0x0097FF40 GASStringManager::FreeStringNode

// FUNCTION: 0x0097FF80
void GASStringManager::SetLeakReportLog(GFxLog *logArg, const char *filenameArg)
{
    pLog = logArg;
    if (filenameArg == 0)
        filenameArg = "";
    FileName = filenameArg;
}

// From src/ThirdParty_Scaleform/0x0097FFD0_FUN_0097FFD0.cpp
// FUNCTION: 0x0097FFD0 std::ghash_set::remove_alt
template void GASStringNodeHash::base_class::remove_alt<GASStringNode *>(GASStringNode *const &);

// FUNCTION: 0x00980080 std::ghash_set::add
template void GASStringNodeHash::base_class::add<GASStringNode *>(GASStringNode *const &, size_t);

// FUNCTION: 0x00980180 std::ghash_set<GASStringNode>::set_raw_capacity
template void GASStringNodeHash::base_class::set_raw_capacity(size_t);

// FUNCTION: 0x009802B0
void GASStringNode::ReleaseNode()
{
    GASStringNode *lowered = pLower;
    if (lowered != this && lowered != 0)
        lowered->Release();
    pManager->StringSet.remove(this);
    pManager->FreeStringNode(this);
}

// FUNCTION: 0x00980310
GASStringNode *GASStringManager::CreateConstStringNode(const char *strArg, size_t lengthArg, UInt32 stringFlagsArg)
{
    GASStringNode *found;
    GASStringKey probe(strArg, GASString::HashFunction(strArg, lengthArg), lengthArg);
    if (StringSet.get_alt(probe, &found))
    {
        found->HashFlags |= stringFlagsArg;
        return found;
    }

    found = AllocStringNode();
    if (found != 0)
    {
        found->RefCount = 0;
        found->Size = (UInt)lengthArg;
        found->pData = strArg;
        found->HashFlags = (UInt32)(probe.HashValue | GASString::Flag_ConstData | stringFlagsArg);
        found->pLower = 0;
        StringSet.add(found);
        return found;
    }
    return &EmptyStringNode;
}

// FUNCTION: 0x009803E0
GASStringNode *GASStringManager::CreateStringNode(const char *strArg, size_t lengthArg)
{
    GASStringNode *found;
    GASStringKey probe(strArg, GASString::HashFunction(strArg, lengthArg), lengthArg);
    if (StringSet.get_alt(probe, &found))
        return found;

    found = AllocStringNode();
    if (found != 0)
    {
        found->pData = AllocTextBuffer(strArg, lengthArg);
        if (found->pData != 0)
        {
            found->RefCount = 0;
            found->Size = (UInt)lengthArg;
            found->HashFlags = (UInt32)probe.HashValue;
            found->pLower = 0;
            StringSet.add(found);
            return found;
        }
        FreeStringNode(found);
    }
    return &EmptyStringNode;
}

// FUNCTION: 0x009804B0
GASStringNode *GASStringManager::CreateStringNode(const char *strArg)
{
    if (strArg == 0)
        return &EmptyStringNode;
    return CreateStringNode(strArg, strlen(strArg));
}

// FUNCTION: 0x009804E0
GASStringNode *GASStringManager::CreateStringNode(const wchar_t *text)
{
    GFxString bytes;
    bytes = text;
    return CreateStringNode(bytes.ToCStr(), bytes.GetSize());
}

// FUNCTION: 0x00980540
GASStringNode *GASStringManager::CreateStringNode(const char *str1Arg, size_t l1Arg, const char *str2Arg, size_t l2Arg)
{
    size_t total = l1Arg + l2Arg;
    char *joined = AllocTextBuffer(total);
    if (joined != 0)
    {
        GASStringNode *found;
        if (l1Arg > 0)
            memcpy(joined, str1Arg, l1Arg);
        if (l2Arg > 0)
            memcpy(joined + l1Arg, str2Arg, l2Arg);
        joined[total] = 0;

        GASStringKey probe(joined, GASString::HashFunction(joined, total), total);
        if (StringSet.get_alt(probe, &found))
        {
            FreeTextBuffer(joined, total);
            return found;
        }

        found = AllocStringNode();
        if (found != 0)
        {
            found->RefCount = 0;
            found->Size = (UInt)total;
            found->pData = joined;
            found->HashFlags = (UInt32)probe.HashValue;
            found->pLower = 0;
            StringSet.add(found);
            return found;
        }
        FreeTextBuffer(joined, total);
    }
    return &EmptyStringNode;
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

// FUNCTION: 0x00980750
GASString GASString::ToUpper() const
{
    GFxString upper = GFxString(pNode->pData).ToUpper();
    GASStringManager *manager = pNode->pManager;
    return GASString(manager->CreateStringNode(upper.ToCStr(), upper.GetSize()));
}

// FUNCTION: 0x009807E0
void GASString::operator=(const char *strArg)
{
    size_t len = strlen(strArg);
    GASStringNode *made = GetManager()->CreateStringNode(strArg, len);
    AssignNode(made);
}

// FUNCTION: 0x00980830
GASString GASString::operator+(const char *suffix) const
{
    size_t length = strlen(suffix);
    GASStringNode *node = pNode;
    GASStringManager *manager = node->pManager;
    return GASString(manager->CreateStringNode(node->pData, node->Size, suffix, length));
}

// FUNCTION: 0x00980870
GASString GASString::operator+(const GASString &str) const
{
    GASStringNode *node = pNode;
    GASStringManager *manager = node->pManager;
    return GASString(manager->CreateStringNode(node->pData, node->Size, str.pNode->pData, str.pNode->Size));
}

// FUNCTION: 0x009808A0
void GASStringNode::ResolveLowercase_Impl()
{
    GFxString lower = GFxString(pData).ToLower();
    GASStringNode *node = pManager->CreateStringNode(lower.ToCStr());
    if (node != pManager->GetEmptyStringNode())
    {
        pLower = node;
        if (node != this)
            node->AddRef();
    }
}

// From src/ThirdParty_Scaleform/0x00980930_FUN_00980930.cpp
// FUNCTION: 0x00980930
GASStringManager::GASStringManager()
{
    pStringNodePages = 0;
    pFreeStringNodes = 0;
    pFreeTextBuffers = 0;
    pTextBufferPages = 0;

    EmptyStringNode.RefCount = 1;
    EmptyStringNode.Size = 0;
    EmptyStringNode.HashFlags = GASString::HashFunction("", 0) | GASString::Flag_ConstData | GASString::Flag_Builtin;
    EmptyStringNode.pData = "";
    EmptyStringNode.pManager = this;
    EmptyStringNode.pLower = &EmptyStringNode;

    StringSet.add(&EmptyStringNode);
}

// Frees the node and text pages; nodes still holding text are leaks: the
// first sixteen are listed in the log with the total.
// FUNCTION: 0x009809A0
GASStringManager::~GASStringManager()
{
    GFxString leaked;
    UInt leakCount = 0;
    while (pStringNodePages)
    {
        StringNodePage *page = pStringNodePages;
        pStringNodePages = page->pNext;
        for (UInt i = 0; i < StringNodePage::StringNodeCount; i++)
        {
            GASStringNode &node = page->Nodes[i];
            if (!node.pData)
                continue;
            if (leakCount < 16)
            {
                leaked += leakCount > 0 ? ", '" : "'";
                leaked += node.pData;
                leaked += "'";
            }
            leakCount++;
            if (!(node.HashFlags & GASString::Flag_ConstData))
                FreeTextBuffer(const_cast<char *>(node.pData), node.Size);
        }
        GFREE(page);
    }
    while (pTextBufferPages)
    {
        void *mem = pTextBufferPages->pMem;
        pTextBufferPages = pTextBufferPages->pNext;
        GFREE(mem);
    }
    if (leakCount && pLog)
    {
        pLog->LogScriptError("ActionScript Memory leaks in movie '%s', including %d string nodes\n", FileName.ToCStr(),
                             leakCount);
        pLog->LogScriptError("Leaked string content: %s\n", leaked.ToCStr());
    }
}

// FUNCTION: 0x00980B30
GASString GASString::ToLower() const
{
    ResolveLowercase();
    GASStringNode *lower = pNode->pLower;
    return GASString(lower ? lower : GetManager()->GetEmptyStringNode());
}

// FUNCTION: 0x00980CF0 GASString::operator!=
