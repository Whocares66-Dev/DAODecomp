// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"

#include "gfx/GFxLog.h"

// FUNCTION: 0x0097FCD0
UInt32 GASString::HashFunction(const char *charArg, size_t lengthArg)
{
    return (UInt32)GFxString::BernsteinHashFunctionCIS(charArg, lengthArg) & Flag_HashMask;
}

void GASString::Clear()
{
    AssignNode(GetManager()->GetEmptyStringNode());
}

UInt GASString::GetLength() const
{
    UInt lengthVar, sizeVar = GetSize();

    if (GetHashFlags() & Flag_LengthIsSize)
    return sizeVar;
    lengthVar = (UInt)GUTF8Util::GetLength(GetBuffer(), GetSize());
    if (lengthVar == sizeVar)
    pNode->HashFlags |= Flag_LengthIsSize;
    return lengthVar;
}

UInt32 GASString::GetCharAt(UInt indexArg) const
{
    if (GetHashFlags() & Flag_LengthIsSize)
    {
        return (UInt32) operator [](indexArg);
    }

    int iVar = (int) indexArg;
    const char* bufVar = GetBuffer();
    UInt32 cVar;

    do
    {
        cVar = GUTF8Util::DecodeNextChar(&bufVar);
        iVar--;

        if (cVar == 0)
        {

            GASSERT(iVar == 0);
            return cVar;
        }
    } while (iVar >= 0);

    return cVar;
}

GASString GASString::AppendChar(UInt32 chArg)
{
    char buffVar[8];
    SPInt indexVar = 0;
    GUTF8Util::EncodeChar(buffVar, &indexVar, chArg);

    return GASString(GetManager()->CreateStringNode(pNode->pData, pNode->Size, buffVar, indexVar));
}

void GASString::Remove(int osAtArg, int lenArg)
{
    GUNUSED2(osAtArg, lenArg);
    GASSERT(0);
}

GASString GASString::Substring(int startArg, int endArg) const
{
    GASSERT(startArg <= endArg);

    if (startArg == endArg)
    return GetManager()->CreateEmptyString();

    int indexVar = 0;
    const char* pVar = GetBuffer();
    const char* start_pointerVar = pVar;

    const char* end_pointerVar = pVar;

    for (;;)
    {
        if (indexVar == startArg)
        {
            start_pointerVar = pVar;
        }

        UInt32 cVar = GUTF8Util::DecodeNextChar(&pVar);
        indexVar++;

        if (indexVar == endArg)
        {
            end_pointerVar = pVar;
            break;
        }

        if (cVar == 0)
        {

            if (indexVar < endArg)
            {
                end_pointerVar = pVar;
            }
            break;
        }
    }

    if (end_pointerVar < start_pointerVar)
    {
        end_pointerVar = start_pointerVar;
    }

    return GetManager()->CreateString(start_pointerVar, (int) (end_pointerVar - start_pointerVar));
}

GASString GASString::ToUpper() const
{
    GFxString strVar = GFxString(pNode->pData).ToUpper();
    return GetManager()->CreateString(strVar, strVar.GetSize());
}

GASString GASString::ToLower() const
{
    ResolveLowercase();
    return GASString(pNode->pLower ? pNode->pLower : GetManager()->GetEmptyStringNode());
}

// FUNCTION: 0x009807E0
void GASString::operator = (const char* strArg)
{
    AssignNode(GetManager()->CreateStringNode(strArg, strlen(strArg)));
}

void GASString::operator += (const char* strArg)
{
    AssignNode(GetManager()->CreateStringNode(pNode->pData, pNode->Size,
    strArg, strlen(strArg)));
}
void GASString::operator += (const GASString& strArg)
{
    AssignNode(GetManager()->CreateStringNode(pNode->pData, pNode->Size,
    strArg.pNode->pData, strArg.pNode->Size));
}

GASString GASString::operator + (const char* strArg) const
{
    return GASString(GetManager()->CreateStringNode(pNode->pData, pNode->Size,
    strArg, strlen(strArg)));
}
GASString GASString::operator + (const GASString& strArg) const
{
    return GASString(GetManager()->CreateStringNode(pNode->pData, pNode->Size,
    strArg.pNode->pData, strArg.pNode->Size));
}

void GASStringNode::ResolveLowercase_Impl()
{
    GFxString strVar = GFxString(pData).ToLower();
    GASStringNode* nodeVar = pManager->CreateStringNode(strVar);

    if (nodeVar != pManager->GetEmptyStringNode())
    {
        pLower = nodeVar;
        if (nodeVar != this)
        nodeVar->AddRef();
    }
}

// FUNCTION: 0x009802B0
void GASStringNode::ReleaseNode()
{
    GASSERT(RefCount == 0);

    if ((pLower != this) && pLower)
    pLower->Release();
    pManager->StringSet.remove(this);
    pManager->FreeStringNode(this);
}

GASStringManager::GASStringManager()
{

    pStringNodePages = 0;
    pFreeStringNodes = 0;

    pFreeTextBuffers = 0;
    pTextBufferPages = 0;

    EmptyStringNode.RefCount = 1;
    EmptyStringNode.Size = 0;
    EmptyStringNode.HashFlags = GASString::HashFunction("", 0) |
    GASString::Flag_ConstData | GASString::Flag_Builtin;
    EmptyStringNode.pData = "";
    EmptyStringNode.pManager = this;
    EmptyStringNode.pLower = &EmptyStringNode;

    StringSet.add(&EmptyStringNode);
}

GASStringManager::~GASStringManager()
{

    GFxString leakReportVar;
    UInt ileaksVar = 0;

    while(pStringNodePages)
    {
        StringNodePage* pageVar = pStringNodePages;
        pStringNodePages = pageVar->pNext;

        for (UInt iVar=0; iVar< pageVar->StringNodeCount; iVar++)
        {
            if (pageVar->Nodes[iVar].pData)
            {
                if (ileaksVar < 16)
                {
                    leakReportVar += (ileaksVar > 0) ? ", '" : "'";
                    leakReportVar += pageVar->Nodes[iVar].pData;
                    leakReportVar += "'";
                }
                ileaksVar++;

                if (!(pageVar->Nodes[iVar].HashFlags & GASString::Flag_ConstData))
                {
                    FreeTextBuffer(const_cast<char*>(pageVar->Nodes[iVar].pData), pageVar->Nodes[iVar].Size);
                }
            }
        }
        GFREE(pageVar);
    }

    while(pTextBufferPages)
    {
        void *memVar = pTextBufferPages->pMem;
        pTextBufferPages = pTextBufferPages->pNext;
        GFREE(memVar);
    }

    if (ileaksVar && pLog.GetPtr())
    {
        pLog->LogScriptError("ActionScript Memory leaks in movie '%s', including %d string nodes\n",
        FileName.ToCStr(), ileaksVar);
        pLog->LogScriptError("Leaked string content: %s\n", leakReportVar.ToCStr());
    }
}

// FUNCTION: 0x0097FF80
void GASStringManager::SetLeakReportLog(GFxLog *logArg, const char *filenameArg)
{
    pLog = logArg;
    FileName= filenameArg ? filenameArg : "";
}

// FUNCTION: 0x0097FD70
void GASStringManager::AllocateStringNodes()
{
    StringNodePage* pageVar = (StringNodePage*) GALLOC(sizeof(StringNodePage));

    if (pageVar)
    {
        pageVar->pNext = pStringNodePages;
        pStringNodePages = pageVar;

        for (UInt iVar=0; iVar < StringNodePage::StringNodeCount; iVar++)
        {
            GASStringNode *nodeVar = &pageVar->Nodes[iVar];

            nodeVar->pData = 0;

            nodeVar->pManager = this;

            nodeVar->pNextAlloc = pFreeStringNodes;
            pFreeStringNodes = nodeVar;
        }
    }
    else
    {

        GASSERT(1);
    }
}

// FUNCTION: 0x0097FDB0
void GASStringManager::AllocateTextBuffers()
{

    void* ppVar = GALLOC(sizeof(TextPage) + 8);
    TextPage* pageVar = (TextPage*) ((((UPInt)ppVar)+7) & ~7);

    if (pageVar)
    {
        pageVar->pMem = ppVar;

        pageVar->pNext = pTextBufferPages;
        pTextBufferPages = pageVar;

        for (UInt iVar=0; iVar < TextPage::BuffCount; iVar++)
        {
            TextPage::Entry *peVar = pageVar->Entries + iVar;
            peVar->pNextAlloc = pFreeTextBuffers;
            pFreeTextBuffers = peVar;
        }
    }
    else
    {

        GASSERT(1);
    }
}

// FUNCTION: 0x0097FE10
char* GASStringManager::AllocTextBuffer(size_t lengthArg)
{
    if (lengthArg < TextPage::BuffSize)
    {
        if (!pFreeTextBuffers)
        AllocateTextBuffers();

        char *buffVar = 0;
        if (pFreeTextBuffers)
        {
            buffVar = pFreeTextBuffers->Buff;
            pFreeTextBuffers = pFreeTextBuffers->pNextAlloc;
        }
        return buffVar;
    }

    return (char*)GALLOC(lengthArg + 1);
}

// FUNCTION: 0x0097FE50
void GASStringManager::FreeTextBuffer(char* bufferArg, size_t lengthArg)
{

    GASSERT(bufferArg);

    if (lengthArg < TextPage::BuffSize)
    {

        ptrdiff_t deltaVar = &reinterpret_cast<TextPage::Entry*>(0)->Buff[0] - (char*)0;
        TextPage::Entry* entryVar = reinterpret_cast<TextPage::Entry*>(bufferArg - deltaVar);

        entryVar->pNextAlloc = pFreeTextBuffers;
        pFreeTextBuffers = entryVar;
        return;
    }

    GFREE(bufferArg);
}

// FUNCTION: 0x0097FE70
char* GASStringManager::AllocTextBuffer(const char* bufferArg, size_t lengthArg)
{
    char *buffVar = AllocTextBuffer(lengthArg);
    if (buffVar)
    {
        memcpy(buffVar, bufferArg, lengthArg);
        buffVar[lengthArg] = 0;
    }
    return buffVar;
}

// FUNCTION: 0x0097FEA0
bool operator == (GASStringNode* nodeArg, const GASStringKey &strArg)
{
    if (nodeArg->Size != strArg.Length)
    return 0;
    return strncmp(nodeArg->pData, strArg.pStr, strArg.Length) == 0;
}

// FUNCTION: 0x00980310
GASStringNode* GASStringManager::CreateConstStringNode(const char* strArg, size_t lengthArg, UInt32 stringFlagsArg)
{
    GASStringNode* nodeVar;
    GASStringKey keyVar(strArg, GASString::HashFunction(strArg, lengthArg), lengthArg);

    if (StringSet.get_alt(keyVar, &nodeVar))
    {

        nodeVar->HashFlags |= stringFlagsArg;
        return nodeVar;
    }

    if ((nodeVar = AllocStringNode()) != 0)
    {
        nodeVar->RefCount = 0;
        nodeVar->Size = (UInt)lengthArg;
        nodeVar->pData = strArg;
        nodeVar->HashFlags= (UInt32)(keyVar.HashValue | GASString::Flag_ConstData | stringFlagsArg);
        nodeVar->pLower = 0;

        StringSet.add(nodeVar);
        return nodeVar;
    }

    return &EmptyStringNode;
}

// FUNCTION: 0x009803E0
GASStringNode* GASStringManager::CreateStringNode(const char* strArg, size_t lengthArg)
{
    GASStringNode* nodeVar;
    GASStringKey keyVar(strArg, GASString::HashFunction(strArg, lengthArg), lengthArg);

    if (StringSet.get_alt(keyVar, &nodeVar))
    return nodeVar;

    if ((nodeVar = AllocStringNode()) != 0)
    {
        nodeVar->pData = AllocTextBuffer(strArg, lengthArg);

        if (nodeVar->pData)
        {
            nodeVar->RefCount = 0;
            nodeVar->Size = (UInt)lengthArg;
            nodeVar->HashFlags= (UInt32)keyVar.HashValue;
            nodeVar->pLower = 0;

            StringSet.add(nodeVar);
            return nodeVar;
        }
        else
        {
            FreeStringNode(nodeVar);
        }
    }

    return &EmptyStringNode;
}

// FUNCTION: 0x009804B0
GASStringNode* GASStringManager::CreateStringNode(const char* strArg)
{
    if (!strArg)
    return &EmptyStringNode;
    return CreateStringNode(strArg, strlen(strArg));
}

GASStringNode* GASStringManager::CreateStringNode(const wchar_t* wstrArg)
{

    GFxString strBuffVar;
    strBuffVar = wstrArg;
    return CreateStringNode(strBuffVar.ToCStr(), strBuffVar.GetSize());
}

// FUNCTION: 0x00980540
GASStringNode* GASStringManager::CreateStringNode(const char* str1Arg, size_t l1Arg,
const char* str2Arg, size_t l2Arg)
{
    GASStringNode* nodeVar;
    size_t lengthVar = l1Arg + l2Arg;
    char* bufferVar = AllocTextBuffer(lengthVar);

    if (bufferVar)
    {
        if (l1Arg > 0) memcpy(bufferVar, str1Arg, l1Arg);
        if (l2Arg > 0) memcpy(bufferVar + l1Arg, str2Arg, l2Arg);
        bufferVar[lengthVar] = 0;

        GASStringKey keyVar(bufferVar, GASString::HashFunction(bufferVar, lengthVar), lengthVar);

        if (StringSet.get_alt(keyVar, &nodeVar))
        {
            FreeTextBuffer(bufferVar, lengthVar);
            return nodeVar;
        }

        if ((nodeVar = AllocStringNode()) != 0)
        {
            nodeVar->RefCount = 0;
            nodeVar->Size = (UInt)lengthVar;
            nodeVar->pData = bufferVar;
            nodeVar->HashFlags= (UInt32)keyVar.HashValue;
            nodeVar->pLower = 0;

            StringSet.add(nodeVar);
            return nodeVar;
        }
        else
        {
            FreeTextBuffer(bufferVar, lengthVar);
        }
    }

    return &EmptyStringNode;
}

GASStringNode* GASStringManager::CreateStringNode(const char* str1Arg, size_t l1Arg,
const char* str2Arg, size_t l2Arg,
const char* str3Arg, size_t l3Arg)
{
    GASStringNode* nodeVar;
    size_t lengthVar = l1Arg + l2Arg + l3Arg;
    char* bufferVar = AllocTextBuffer(lengthVar);

    if (bufferVar)
    {
        if (l1Arg > 0) memcpy(bufferVar, str1Arg, l1Arg);
        if (l2Arg > 0) memcpy(bufferVar + l1Arg, str2Arg, l2Arg);
        if (l3Arg > 0) memcpy(bufferVar + l1Arg + l2Arg, str3Arg, l3Arg);
        bufferVar[lengthVar] = 0;

        GASStringKey keyVar(bufferVar, GASString::HashFunction(bufferVar, lengthVar), lengthVar);

        if (StringSet.get_alt(keyVar, &nodeVar))
        {
            FreeTextBuffer(bufferVar, lengthVar);
            return nodeVar;
        }

        if ((nodeVar = AllocStringNode()) != 0)
        {
            nodeVar->RefCount = 0;
            nodeVar->Size = (UInt)lengthVar;
            nodeVar->pData = bufferVar;
            nodeVar->HashFlags= (UInt32)keyVar.HashValue;
            nodeVar->pLower = 0;

            StringSet.add(nodeVar);
            return nodeVar;
        }
        else
        {
            FreeTextBuffer(bufferVar, lengthVar);
        }
    }

    return &EmptyStringNode;
}
