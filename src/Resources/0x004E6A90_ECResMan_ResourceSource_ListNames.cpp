#include <hash_map>
#include <string>
#include <utility>

namespace std {
template<> wstring::basic_string();
template<> wstring::~basic_string();
template<> void list<wstring>::push_back(const wstring&);
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool EndsWith(const ECString& suffix, unsigned count);
    void Insert(const wchar_t* text, unsigned position);
};

template<class Key> struct ECHashParams {};

template<class Key, class Value, class Params>
class ECHashMap : public stdext::hash_map<Key, Value> {
public:
    typedef stdext::hash_map<Key, Value> Base;
    typedef std::pair<typename Base::iterator, bool> Cursor;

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

private:
    Key unk28;
    Value unk2C;
};
}

class String : public ECBase::ECString {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

class Resource {
public:
    int UpdateLoadState();

    ECBase::ECString name;
    char pad1C[0x3a - 0x1c];
    unsigned char unk3A;
};

namespace ECResMan {
class NameList {
public:
    NameList(std::wstring name = std::wstring());
    ~NameList();
    void Splice(NameList* other);
    bool Contains(const ECBase::ECString& name);

    std::list<std::wstring> items;
    std::wstring name;
};

class ResourceMap : public ECBase::ECHashMap<std::wstring*, Resource*, ECBase::ECHashParams<std::wstring*> > {};

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned a, unsigned b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned size) = 0;
    virtual bool ListNames(NameList* names, String* type, unsigned char loaded, unsigned unread);

private:
    std::wstring name;
    ResourceMap map;
};
}

// FUNCTION: 0x004E6A90
bool ECResMan::ResourceSource::ListNames(NameList* names, String* type, unsigned char loaded, unsigned unread) {
    NameList found;
    ECBase::ECString suffix;
    unsigned count = type->size();
    if (count > 0) {
        type->ToLowerAscii(&suffix);
        if (*suffix.c_str() != L'.') {
            suffix.Insert(L".", 0);
            ++count;
        }
    }

    ResourceMap::Cursor cursor = map.First();
    while (cursor.second) {
        Resource* resource = map.GetValue(cursor);
        const ECBase::ECString* name = static_cast<const ECBase::ECString*>(map.GetKey(cursor));
        if (resource && !resource->unk3A &&
            (loaded == 0 || (loaded == 1 && resource->UpdateLoadState() == 2))) {
            if (count == 0 || resource->name.EndsWith(suffix, count) == true) {
                if (!names->Contains(*name))
                    found.items.push_back(*name);
            }
        }
        map.Next(cursor);
    }
    names->Splice(&found);
    return true;
}
