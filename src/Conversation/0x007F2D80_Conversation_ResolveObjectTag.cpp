// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <intrin.h>
namespace std {
struct wstring {
    char unk0[20];
    unsigned length;
    unsigned capacity;
    ~wstring();
    unsigned short operator[](unsigned int index);
    wstring substr(unsigned int pos, unsigned int n);
};
template<class T>
struct vector {
    vector(const vector&);
    int unk0;
    T* first;
    T* last;
    T* limit;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline T& operator[](unsigned i) {
        static T empty;
        return i < size() ? first[i] : empty;
    }
    unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    ECDynArray(const ECDynArray&);
};
class ECString : public std::wstring {
public:
    bool operator==(const wchar_t* text);
    bool operator==(const ECString& other);
    bool StartsWith(const wchar_t* s, unsigned int n);
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
    int value;
};
}

class CCParty {
public:
    char pad0[0x1e8];
    SmartData::Attribute leader;
    char pad1[0x234 - 0x1e8 - 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
};

class CCObject {
public:
    char pad0[0xb8];
    ECBase::ECString tagText;
    int FindNearestByTag(ECBase::ECString* tag, unsigned char includeInactive, float maxDistance, unsigned char* found);
};

class CCCreature : public CCObject {};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};

class String {
public:
    long WideToLongSigned() const;
};

class Core {
public:
    template<class T> T& VectorAt(unsigned int index);
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    static int __cdecl ResolveObjectTag(std::wstring* tag, int ownerId, int includeInactive, int index, unsigned char* foundFlag);
};

// FUNCTION: 0x007F2D80
int __cdecl Conversation::ResolveObjectTag(std::wstring* tag, int ownerId, int includeInactive, int index, unsigned char* foundFlag)
{
    ECBase::ECString* s = reinterpret_cast<ECBase::ECString*>(tag);
    if (s->operator==(L"OWNER")) return ownerId;
    if (s->operator==(L"PLAYER")) {
        CCParty* party = g_clientExoApp->GetParty();
        return party->leader.Get();
    }
    unsigned length = tag->length;
    _ReadBarrier();
    if (length > 9 && s->StartsWith(L"HENCH", 5)) {
        CCParty* party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int> list(party->activePartyIds);
        if (tag->operator[](5) == L':') {
            std::wstring name = tag->substr(6, 0xffffffff);
            for (unsigned int i = 1; i < list.size(); ++i) {
                CCObject* obj = g_clientExoApp->GetObjectById(list[i]);
                if (obj != 0 &&
                    obj->tagText.operator==(reinterpret_cast<const ECBase::ECString&>(name))) {
                    int found = reinterpret_cast<Core*>(&list)->VectorAt<unsigned>(i);
                    return found;
                }
            }
        } else {
            if (index == 0) {
                index = reinterpret_cast<const String&>(tag->substr(9, 0xffffffff)).WideToLongSigned();
            }
            if (list.size() > (unsigned int)index) {
                int v = reinterpret_cast<Core*>(&list)->VectorAt<unsigned>(index);
                return v == ownerId ? -1 : v;
            }
        }
    } else {
        CCCreature* obj = g_clientExoApp->GetCreatureById(ownerId);
        if (obj == 0) {
            CCParty* party = g_clientExoApp->GetParty();
            unsigned int leader = party->leader.Get();
            obj = g_clientExoApp->GetCreatureById(leader);
        }
        if (obj) return obj->FindNearestByTag(s, includeInactive, 0.0f, foundFlag);
    }
    return -1;
}



