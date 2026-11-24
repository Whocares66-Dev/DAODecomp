// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"

#include "gfx/GFxLog.h"

// FUNCTION: 0x0097FCD0
UInt32 GASString::HashFunction(const char *charArg, size_t lengthArg)
{
    return (UInt32)GFxString::BernsteinHashFunctionCIS(charArg, lengthArg) & Flag_HashMask;
}

// FUNCTION: 0x009807E0
void GASString::operator = (const char* strArg)
{
    AssignNode(GetManager()->CreateStringNode(strArg, strlen(strArg)));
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

