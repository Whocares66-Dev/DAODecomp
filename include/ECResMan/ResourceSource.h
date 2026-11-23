#pragma once
#include <hash_map>
#pragma push_macro("EndsWith")
#undef EndsWith
#pragma push_macro("ECString")
#ifdef ECString
// Some includers give the resource string its own VC8 specialization.
#undef ECString
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string();
    basic_string(const wchar_t*);
    basic_string(const basic_string&);
    ~basic_string();
    int FUN_004C10F0(const wchar_t*, unsigned);
    unsigned size() const { return length; }
    const wchar_t* c_str() const { return capacity >= 8 ? storage.pointer : storage.buffer; }
private:
    int allocatorStorage;
    union { wchar_t buffer[8]; wchar_t* pointer; } storage;
    unsigned length;
    unsigned capacity;
};
}
#else
#define DAO_WSTRING_CONCAT_OPERATIONS
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#pragma push_macro("substr")
#undef substr
// ResourceSource calls two out-of-line members of the VC8 wide string.
// Extend the declaration at the same point used by SQProgramBuilderXML2.h.
#define storagePadding storagePadding; \
    basic_string& operator=(const wchar_t*); \
    int FUN_004C10F0(const wchar_t*, unsigned) const; \
    bool operator<(const basic_string*) const; \
    __forceinline basic_string substr(int offset, unsigned count) { \
        return static_cast<const basic_string&>(*this).substr(unsigned(offset), count); \
    }
#include "ECBase/ECString.h"
#undef storagePadding
#pragma pop_macro("substr")
#undef DAO_EXTERNAL_WSTRING_OPERATIONS
#undef DAO_WSTRING_CONCAT_OPERATIONS
#endif

#include <string>
#include <utility>
#include <vector>
#include "Multithreading/Mutex.h"

namespace std {
template<> void list<wstring>::push_back(const wstring&);
}

namespace ECBase {
template<class Key> struct ECHashParams {};
}

class String : public ECBase::ECString {
public:
    std::wstring* ToLowerAscii(std::wstring*);
};

class ResourceName : public ECBase::ECString {
public:
    __forceinline bool EndsWith(const ECBase::ECString& suffix, unsigned count) {
        return ECBase::ECString::EndsWith((void*)&suffix, count);
    }
};

class Resource {
public:
    ~Resource();
    int UpdateLoadState();
    static void operator delete(void*);

    __forceinline bool CanClose() {
        if (referenceCount > 0 && UpdateLoadState() != 1)
            return false;
        return true;
    }

    ResourceName name;                       // +0x00
    char pad1C[0x38 - 0x1c];
    unsigned short referenceCount;               // +0x38
    unsigned char unk3A;
};

namespace ECBase {
template<class Key, class Value, class Params>
class ECHashMap : public stdext::hash_map<Key, Value> {
public:
    typedef stdext::hash_map<Key, Value> Base;
    typedef typename Base::iterator Iterator;
    typedef std::pair<Iterator, bool> Cursor;

    void Previous(Cursor* cursor) {
        if (cursor->second) {
            if (cursor->first == Base::begin()) {
                cursor->second = false;
                return;
            }
            --cursor->first;
        }
    }

    Cursor erase(Cursor* cursor);

    __forceinline void Last(Cursor* cursor) {
        cursor->second = false;
        if (!empty()) {
            cursor->first = end();
            cursor->second = true;
        }
        Previous(cursor);
    }

    __forceinline Cursor First() {
        Cursor cursor;
        if (!empty()) {
            cursor.first = begin();
            cursor.second = true;
        }
        return cursor;
    }

    __forceinline const Key& GetKey(Cursor& cursor) {
        return cursor.second ? cursor.first->first : unk28;
    }

    __forceinline Value& GetValue(Cursor& cursor) {
        return cursor.second ? cursor.first->second : unk2C;
    }

    __forceinline void Next(Cursor& cursor) {
        if (cursor.second) {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }

    Key unk28;
    Value unk2C;
};
}

namespace ECResMan {
class NameList {
public:
    NameList(std::wstring name = std::wstring());
    ~NameList();
    void Splice(NameList*);
    bool Contains(const ECBase::ECString&);

    std::list<std::wstring> items;
    std::wstring name;
};

class ResourceMap : public ECBase::ECHashMap<std::wstring*, Resource*, ECBase::ECHashParams<std::wstring*> > {
public:
    ResourceMap(const unsigned char&, const unsigned char&) {
        unk28 = 0;
        unk2C = 0;
    }
    void** Find(void*);

    typedef Cursor Position;
    __forceinline Position FirstPosition() { return First(); }
    __forceinline int Key(const Position& p) {
        return (int)(p.second ? p.first->first : unk28);
    }
    __forceinline Resource* const& Value(const Position& p) {
        return p.second ? p.first->second : unk2C;
    }
    __forceinline void Next(Position& p) {
        ECBase::ECHashMap<std::wstring*, Resource*, ECBase::ECHashParams<std::wstring*> >::Next(p);
    }
};

class ResourceSource {
public:
    ResourceSource(const std::wstring&, int, unsigned char);
    virtual ~ResourceSource();
    virtual bool RequestRead(Resource*, unsigned int, unsigned int, bool) = 0;
    virtual void* Find(void*);
    virtual bool Empty(bool, bool) = 0;
    virtual bool Add(void*, unsigned int) = 0;
    virtual bool ListNames(NameList*, String*, unsigned char, unsigned int);
    virtual bool Decrypt(void*, unsigned int);
    virtual void Close();
    virtual int GetSortRank() = 0;

    std::wstring GetFileName();
    bool Lock(bool);
    bool Unlock();
    void AddReference();
    void RemoveReference();
    int GetReferenceCount();
    int ComesBefore(void*);

    std::wstring name;                           // +0x04
    ResourceMap map;                             // +0x20
    std::vector<std::wstring> list;               // +0x50
    unsigned int priority;                      // +0x60
    int refCount;                               // +0x64
    bool closed;                                // +0x68
    bool open;                                  // +0x69
    unsigned char flag6a;
    Multithreading::Mutex mutex;                // +0x6C
};
}
#pragma pop_macro("ECString")
#pragma pop_macro("EndsWith")
