#ifndef INC_GFXASSTRING_H
#define INC_GFXASSTRING_H

#include "GTypes.h"
#include "GTLTypes.h"
#include "GRefCount.h"

#include "GUTF8Util.h"
#include "GFxString.h"

#include <string.h>
#ifdef GFC_OS_PS3
#include <wctype.h>
#endif

class GASString;
class GASStringManager;
struct GASStringNode;

class GFxLog;

struct GASStringNode
{

    const char *pData;
    GASStringManager *pManager;
    union {
        GASStringNode *pLower;
        GASStringNode *pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    UInt Size;

    GASStringManager *GetManager() const
    {
        return pManager;
    }
    inline UInt32 GetHashCode()
    {
        return HashFlags & 0x00FFFFFF;
    }

    void AddRef()
    {
        RefCount++;
    }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode(); // 0x009802B0

    void ResolveLowercase_Impl(); // 0x009808A0

    void ResolveLowercase()
    {

        GASSERT(pLower == 0);
        ResolveLowercase_Impl();
    }
};

struct GASStringNodeHolder
{
    GASStringNode *pNode;
};

class GASString : public GASStringNodeHolder
{
    friend class GASStringManager;
    friend class GASStringBuiltinManager;

  public:
    explicit GASString(GASStringNode *nodeArg)
    {
        pNode = nodeArg;
        pNode->AddRef();
    }

    GASString(const GASString &srcArg)
    {
        pNode = srcArg.pNode;
        pNode->AddRef();
    }
    ~GASString()
    {
        pNode->Release();
    }

    void Clear();

    const char *ToCStr() const
    {
        return pNode->pData;
    }
    const char *GetBuffer() const
    {
        return pNode->pData;
    }

    UInt GetSize() const
    {
        return pNode->Size;
    }
    bool IsEmpty() const
    {
        return pNode->Size == 0;
    }

    UInt GetHashFlags() const
    {
        return pNode->HashFlags;
    }
    UInt GetHash() const
    {
        return GetHashFlags() & Flag_HashMask;
    }

    GASStringNode *GetNode() const
    {
        return pNode;
    }
    GASStringManager *GetManager() const
    {
        return pNode->GetManager();
    }

    static UInt32 HashFunction(const char *pchar, size_t length); // 0x0097FCD0

    UInt GetLength() const;
    UInt32 GetCharAt(UInt index) const;

    GASString AppendChar(UInt32 ch);

    void Remove(int posAt, int len = 1);

    GASString Substring(int start, int end) const;

    GASString ToUpper() const;
    GASString ToLower() const;

    void operator=(const char *str); // 0x009807E0
    void operator=(const GASString &srcArg)
    {
        AssignNode(srcArg.pNode);
    }

    void operator+=(const char *str);
    void operator+=(const GASString &str);
    GASString operator+(const char *str) const;
    GASString operator+(const GASString &str) const;

    bool operator==(const GASString &strArg) const
    {
        return pNode == strArg.pNode;
    }
    bool operator!=(const GASString &strArg) const
    {
        return pNode != strArg.pNode;
    }
    bool operator==(const char *strArg) const
    {
        return gfc_strcmp(pNode->pData, strArg) == 0;
    }
    bool operator!=(const char *strArg) const
    {
        return !operator==(strArg);
    }

    bool operator<(const char *strArg) const
    {
        return gfc_strcmp(ToCStr(), strArg) < 0;
    }
    bool operator<(const GASString &strArg) const
    {
        return *this < strArg.ToCStr();
    }
    bool operator>(const char *strArg) const
    {
        return gfc_strcmp(ToCStr(), strArg) > 0;
    }
    bool operator>(const GASString &strArg) const
    {
        return *this > strArg.ToCStr();
    }

    char operator[](UInt indexArg) const
    {
        GASSERT(indexArg < pNode->Size);
        return pNode->pData[indexArg];
    }

    bool IsNotPath() const
    {
        return (GetHashFlags() & GASString::Flag_IsNotPath) != 0;
    }
    void SetPathFlags(UInt32 flagsArg) const
    {
        pNode->HashFlags |= flagsArg;
    }

    bool IsBuiltin() const
    {
        return (GetHashFlags() & GASString::Flag_Builtin) != 0;
    }

    bool IsStandardMember() const
    {
        return (GetHashFlags() & GASString::Flag_StandardMember) != 0;
    }
    bool IsCaseInsensitive() const
    {
        return (GetHashFlags() & GASString::Flag_CaseInsensitive) != 0;
    }

    void AssignNode(GASStringNode *nodeArg)
    {
        nodeArg->AddRef();
        pNode->Release();
        pNode = nodeArg;
    }

    enum FlagConstants
    {
        Flag_HashMask = 0x00FFFFFF,
        Flag_FlagMask = 0xFF000000,

        Flag_Builtin = 0x80000000,
        Flag_ConstData = 0x40000000,
        Flag_StandardMember = 0x20000000,

        // a standard member that also matches in lower case (the member
        // table's flag, GFxASCharacter::InitStandardMembers 0x0097F310)
        Flag_CaseInsensitive = 0x10000000,

        Flag_PathCheck = 0x04000000,
        Flag_IsNotPath = 0x02000000,
    };

    inline void ResolveLowercase() const
    {
        if (pNode->pLower == 0)
            pNode->ResolveLowercase();
    }

    inline bool Compare_CaseCheck(const GASString &strArg, bool caseSensitiveArg) const
    {
        if (caseSensitiveArg)
            return pNode == strArg.pNode;

        ResolveLowercase();
        strArg.ResolveLowercase();
        return pNode->pLower == strArg.pNode->pLower;
    }

    inline bool CompareBuiltIn_CaseCheck(const GASString &strArg, bool caseSensitiveArg) const
    {
        GASSERT((pNode->HashFlags & Flag_Builtin) != 0);
        if (caseSensitiveArg)
            return pNode == strArg.pNode;

        strArg.ResolveLowercase();
        return pNode->pLower == strArg.pNode->pLower;
    }

    inline bool CompareBuiltIn_CaseInsensitive(const GASString &strArg) const
    {
        GASSERT((pNode->HashFlags & Flag_Builtin) != 0);

        strArg.ResolveLowercase();
        return pNode->pLower == strArg.pNode->pLower;
    }

    inline bool Compare_CaseInsensitive_Resolved(const GASString &strArg) const
    {
        GASSERT(pNode->pLower != 0);

        strArg.ResolveLowercase();
        return pNode->pLower == strArg.pNode->pLower;
    }

    inline bool CompareBuiltIn_CaseInsensitive_Unchecked(const GASString &strArg) const
    {
        GASSERT((pNode->HashFlags & Flag_Builtin) != 0);
        GASSERT(strArg.pNode->pLower != 0);
        return pNode->pLower == strArg.pNode->pLower;
    }

    struct NoCaseKey
    {
        const GASString *pStr;
        NoCaseKey(const GASString &strArg) : pStr(&strArg)
        {
            strArg.ResolveLowercase();
        }
    };

    bool operator==(const NoCaseKey &strKeyArg) const
    {
        return strKeyArg.pStr->Compare_CaseInsensitive_Resolved(*this);
    }
    bool operator!=(const NoCaseKey &strKeyArg) const
    {
        return !strKeyArg.pStr->Compare_CaseInsensitive_Resolved(*this);
    }

    struct RawCompareKey
    {
        const char *pStr;
        size_t Hash;

        RawCompareKey(const char *strArg, size_t lengthArg)
        {
            pStr = strArg;
            Hash = GASString::HashFunction(strArg, lengthArg);
        }
    };

    bool operator==(const RawCompareKey &strKeyArg) const
    {
        return operator==(strKeyArg.pStr);
    }
    bool operator!=(const RawCompareKey &strKeyArg) const
    {
        return operator!=(strKeyArg.pStr);
    }
};

struct GASStringKey
{
    const char *pStr;
    size_t HashValue;
    size_t Length;

    GASStringKey(const GASStringKey &srcArg) : pStr(srcArg.pStr), HashValue(srcArg.HashValue), Length(srcArg.Length)
    {
    }
    GASStringKey(const char *strArg, size_t hashValueArg, size_t lengthArg)
        : pStr(strArg), HashValue(hashValueArg), Length(lengthArg)
    {
    }
};

template <class C> class GASStringNodeHashFunc
{
  public:
    typedef C value_type;

    size_t operator()(const C &data) const
    {
        return data->HashFlags;
    }

    size_t operator()(const GASStringKey &str) const
    {
        return str.HashValue;
    }

    static size_t get_cached_hash(const C &data)
    {
        return data->HashFlags;
    }
    static void set_cached_hash(C &data, size_t hashValue)
    {
        GUNUSED2(data, hashValue);
    }

    static C &get_value(C &data)
    {
        return data;
    }
    static const C &get_value(const C &data)
    {
        return data;
    }
};

typedef GTL::ghash_set_uncached<GASStringNode *, GASStringNodeHashFunc<GASStringNode *> > GASStringNodeHash;

class GASStringManager
{
    friend class GASString;
    friend struct GASStringNode;

    GASStringNodeHash StringSet;

    struct StringNodePage
    {
        enum
        {
            StringNodeCount = 127
        };

        GASStringNode Nodes[StringNodeCount];

        StringNodePage *pNext;
    };

    struct TextPage
    {

        enum
        {
            BuffSize = (sizeof(void *) <= 4) ? (sizeof(void *) * 3) : (sizeof(void *) * 2),

            BuffCount = (2048 / BuffSize) - 2
        };

        struct Entry
        {
            union {
                Entry *pNextAlloc;
                char Buff[BuffSize];
            };
        };

        Entry Entries[BuffCount];
        TextPage *pNext;
        void *pMem;
    };

    GASStringNode *pFreeStringNodes;

    StringNodePage *pStringNodePages;

    TextPage::Entry *pFreeTextBuffers;
    TextPage *pTextBufferPages;

    GASStringNode EmptyStringNode;

    GPtr<GFxLog> pLog;
    GFxString FileName;

    void AllocateStringNodes(); // 0x0097FD70
    void AllocateTextBuffers(); // 0x0097FDB0

    GASStringNode *AllocStringNode()
    {
        if (!pFreeStringNodes)
            AllocateStringNodes();

        GASStringNode *nodeVar = pFreeStringNodes;
        if (pFreeStringNodes)
            pFreeStringNodes = nodeVar->pNextAlloc;
        return nodeVar;
    }

    void FreeStringNode(GASStringNode *nodeArg)
    {
        if (nodeArg->pData)
        {
            if (!(nodeArg->HashFlags & GASString::Flag_ConstData))
                FreeTextBuffer(const_cast<char *>(nodeArg->pData), nodeArg->Size);
            nodeArg->pData = 0;
        }

        nodeArg->pNextAlloc = pFreeStringNodes;
        pFreeStringNodes = nodeArg;
    }

    char *AllocTextBuffer(size_t length); // 0x0097FE10

    char *AllocTextBuffer(const char *pbuffer, size_t length); // 0x0097FE70
    void FreeTextBuffer(char *pbuffer, size_t length);         // 0x0097FE50

    GASStringNode *CreateConstStringNode(const char *pstr, size_t length, UInt32 stringFlags); // 0x00980310

    GASStringNode *CreateStringNode(const char *pstr);                // 0x009804B0
    GASStringNode *CreateStringNode(const char *pstr, size_t length); // 0x009803E0

    GASStringNode *CreateStringNode(const char *pstr1, size_t l1, const char *pstr2, size_t l2); // 0x00980540
    GASStringNode *CreateStringNode(const char *pstr1, size_t l1, const char *pstr2, size_t l2, const char *pstr3,
                                    size_t l3);

    GASStringNode *CreateStringNode(const wchar_t *pwstr);

    GASStringNode *GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }

  public:
    GASStringManager();
    ~GASStringManager();

    void SetLeakReportLog(GFxLog *plog, const char *pfilename); // 0x0097FF80

    GASString CreateEmptyString()
    {
        return GASString(GetEmptyStringNode());
    }

    GASString CreateString(const char *strArg)
    {
        return GASString(CreateStringNode(strArg));
    }
    GASString CreateString(const char *strArg, size_t lengthArg)
    {
        return GASString(CreateStringNode(strArg, lengthArg));
    }
    GASString CreateString(const GFxString &strArg)
    {
        return GASString(CreateStringNode(strArg.ToCStr(), strArg.GetSize()));
    }
    GASString CreateConstString(const char *strArg, size_t lengthArg, UInt32 stringFlagsArg = 0)
    {
        return GASString(CreateConstStringNode(strArg, lengthArg, stringFlagsArg));
    }
    GASString CreateConstString(const char *strArg)
    {
        return GASString(CreateConstStringNode(strArg, gfc_strlen(strArg), 0));
    }

    GASString CreateString(const wchar_t *wstrArg)
    {
        return GASString(CreateStringNode(wstrArg));
    }
};

struct GASStringHashFunctor
{
    inline size_t operator()(const GASString &strArg) const
    {

        return strArg.GetHashFlags();
    }

    inline size_t operator()(const GASString::NoCaseKey &ikeyArg) const
    {
        return ikeyArg.pStr->GetHashFlags();
    }
    inline size_t operator()(const GASString::RawCompareKey &ikeyArg) const
    {
        return ikeyArg.Hash;
    }
};

template <class U> class GASStringHash : public GTL::ghash_uncached<GASString, U, GASStringHashFunctor>
{
    typedef GASStringHash<U> self;
    typedef GTL::ghash_uncached<GASString, U, GASStringHashFunctor> base_class;

  public:
    GASStringHash()
    {
    }
    GASStringHash(int size_hint) : base_class(size_hint)
    {
    }
    GASStringHash(const self &src) : base_class(src)
    {
    }
    ~GASStringHash()
    {
    }

    void operator=(const self &src)
    {
        base_class::operator=(src);
    }

    bool get_CaseInsensitive(const GASString &key, U *pvalue) const
    {
        GASString::NoCaseKey ikey(key);
        return base_class::get_alt(ikey, pvalue);
    }

    const U *get_CaseInsensitive(const GASString &key) const
    {
        GASString::NoCaseKey ikey(key);
        return base_class::get_alt(ikey);
    }
    U *get_CaseInsensitive(const GASString &key)
    {
        GASString::NoCaseKey ikey(key);
        return base_class::get_alt(ikey);
    }

    bool get_CaseCheck(const GASString &key, U *pvalue, bool caseSensitive) const
    {
        return caseSensitive ? base_class::get(key, pvalue) : get_CaseInsensitive(key, pvalue);
    }
    const U *get_CaseCheck(const GASString &key, bool caseSensitive) const
    {
        return caseSensitive ? base_class::get(key) : get_CaseInsensitive(key);
    }
    U *get_CaseCheck(const GASString &key, bool caseSensitive)
    {
        return caseSensitive ? base_class::get(key) : get_CaseInsensitive(key);
    }

    typedef typename base_class::const_iterator const_iterator;
    typedef typename base_class::iterator iterator;

    iterator find_CaseInsensitive(const GASString &key)
    {
        GASString::NoCaseKey ikey(key);
        return base_class::find_alt(ikey);
    }
    iterator find_CaseCheck(const GASString &key, bool caseSensitive)
    {
        return caseSensitive ? base_class::find(key) : find_CaseInsensitive(key);
    }

    void set_CaseCheck(const GASString &key, const U &value, bool caseSensitive)
    {
        iterator it = find_CaseCheck(key, caseSensitive);
        if (it != base_class::end())
        {
            it->second = value;
        }
        else
        {
            base_class::add(key, value);
        }
    }

    void remove_CaseInsensitive(const GASString &key)
    {
        GASString::NoCaseKey ikey(key);
        base_class::remove_alt(ikey);
    }

    void remove_CaseCheck(const GASString &key, bool caseSensitive)
    {
        if (caseSensitive)
            base_class::remove(key);
        else
            remove_CaseInsensitive(key);
    }
};

#endif
