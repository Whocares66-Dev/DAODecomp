// Transitional (cluster AD, 2026-11-24): master's old AddInRecord.h with its private std::wstring/vector/ECString views,
// kept only for the units that cannot move to the real include/AddInRecord.h yet. Their blocker is ECString.h's constructor
// shape (dev/2026-11-24-cluster-AD.md). Delete this file when its last includer moves.
#pragma once
// Legacy callers supply their own STL declarations and iterator specializations.
#ifdef DAO_CREDITS_WSTRING_OPERATIONS
#include "ECBase/ECString.h"

struct PrereqItem;
class AddInRecord;
namespace std {
template<> class vector<PrereqItem, allocator<PrereqItem> > {
public:
    int pad[4];
    vector(unsigned int);
    vector(const vector&);
    void _Tidy();
    ~vector() { _Tidy(); }
    void* operator=(void*);
};
template<> class vector<AddInRecord, allocator<AddInRecord> > {
public:
    vector(const vector&);
    void push_back(const AddInRecord&);
    void _Tidy();
    ~vector() { _Tidy(); }
    int unk0;
    AddInRecord* first;
    AddInRecord* last;
    AddInRecord* capacity;
    unsigned size() const;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void*);
    void Clear(bool);
    static T s_default;
    T& operator[](unsigned i) {
        return !this->first || i>=this->size() ? s_default : this->first[i];
    }
};
}
#else
namespace std { class wstring; }
namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    bool operator==(const wchar_t* text);
    std::wstring Left(unsigned n);
};
template<class T> class ECDynArray {
public:
    void* operator=(void* other);
};
}
namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int find(wchar_t c, unsigned pos);
};
template<class T> class vector : public ECBase::ECDynArray<T> {
public:
    using ECBase::ECDynArray<T>::operator=;
    vector(unsigned int n);
    vector(const vector& other);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}
struct PrereqItem;
#endif
class AddInRecord {
public:
    AddInRecord();
    std::wstring w00;
    std::wstring w1c;
    std::wstring w38;
    std::wstring w54;
    std::wstring w70;
    std::wstring w8c;
    std::wstring wa8;
    std::wstring wc4;
    std::wstring we0;
    std::wstring wfc;
    std::wstring w118;
    std::wstring w134;
    int pad150;
    int sortKey;
    int pad158;
    unsigned char pad15c;
    bool field15d;
    unsigned char b15e;
    unsigned char b15f;
    unsigned char b160;
    unsigned char pad161;
    unsigned char pad162;
    unsigned char pad163;
    int i164;
    int pad168;
    unsigned char b16c;
    unsigned char pad16d;
    unsigned char pad16e;
    unsigned char pad16f;
    int pad170;
    unsigned char b174;
    unsigned char b175;
    unsigned char b176;
    union { unsigned char b177; bool unk177; };
    int i178;
    std::wstring w17c;
    std::wstring w198;
    std::wstring w1b4;
    std::wstring w1d0;
    std::wstring w1ec;
    std::wstring w208;
    std::wstring w224;
    std::wstring w240;
    std::wstring w25c;
    std::wstring w278;
    std::vector<PrereqItem> v294;
    ~AddInRecord();
    AddInRecord(const AddInRecord& source);
    void* operator=(void* source);
    bool UidEqualsNoCase(void* other);
    void CheckGameVersion();
    void* GetLocalizedText();
    static bool __stdcall Less(AddInRecord a, AddInRecord b);
};


// Layout evidence: sizeof(AddInRecord) == 0x2A4; no bases or virtual slots.
inline bool __stdcall operator<(AddInRecord a, AddInRecord b)
{
    return a.sortKey < b.sortKey;
}

class String {
public:
#ifdef DAO_CREDITS_WSTRING_OPERATIONS
    ECBase::ECString ToLowerAscii();
#else
    std::wstring ToLowerAscii();
#endif
    float WideToFloat();
};

class GameObj {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual std::wstring GetVersion() const;
};

class EclipseGame {
public:
    int pad0[0xc8 / 4];
    GameObj* unkC8;
    static EclipseGame* Get();
#ifdef DAO_CREDITS_WSTRING_OPERATIONS
    std::vector<AddInRecord>* GetAddInManager();
#endif
};

#include "Stub.h"

struct CClientOptions {
    char pad0[0x118];
    Stub stub118;
};

extern CClientOptions* g_ClientOptions;



#ifdef DAO_CREDITS_WSTRING_OPERATIONS
inline unsigned std::vector<AddInRecord, std::allocator<AddInRecord> >::size() const {
    return first == 0 ? 0 : unsigned(last - first);
}
#endif
