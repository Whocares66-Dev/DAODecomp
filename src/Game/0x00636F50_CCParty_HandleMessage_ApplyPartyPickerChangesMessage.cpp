#include <hash_map>
// Candidate for 0x00636F50 CCParty::HandleMessage_ApplyPartyPickerChangesMessage.

namespace SmartData {
template<class T>
class Attribute {
public:
    char pad[16];
    T Get();
    T* GetAddress_0xC();
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

struct AIMaster {
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void SetObject(unsigned int index, unsigned int value);
};
class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    int pad28[(0x50-0x28)/4];

};

class CCModule {
public:
    char pad0[0x4];
    SmartData::Attribute<unsigned int> field_0x4;
};

class CCCreature;
class CClientExoApp {
public:
    CCModule* GetModule();
    CCCreature* GetCreatureById(unsigned int id);
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

struct PartyPickerEntry {
    char pad[0x58];
    SmartData::Attribute<unsigned int> id;      // +0x58
    char pad0[0x90 - 0x58 - 0x10];
    SmartData::Attribute<int> wantState;        // +0x90
};

extern "C" void __cdecl _invalid_parameter_noinfo();
struct FollowerInfo { int state, substate; unsigned char locked, unk; };
namespace ECBase {
template<class K> struct ECHashParams : stdext::hash_compare<K> {
    size_t operator()(const K& key) const { return key; }
    bool operator()(const K& a, const K& b) const { return a < b; }
};
template<class K,class V> class ECHashMap {
public:
    stdext::hash_map<K,V,ECHashParams<K> > map;
    K defaultKey;
    V defaultValue;
    __forceinline V& operator[](const K& key) {
        if (!map.empty()) {
            stdext::hash_map<K,V,ECHashParams<K> >::iterator it = map.lower_bound(key);
            if (it != map.end()) return it->second;
        }
        return defaultValue;
    }
};
}

class CCParty {
public:
    char pad0[0x270];
    SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*> > partyPickerList;
    char pad1[0x2a8 - 0x270 - 0x10];
    ECBase::ECHashMap<unsigned int, FollowerInfo> followerStates;
    void ClearPartyPickerList();
    bool HandleMessage_ApplyPartyPickerChangesMessage(void* message);
};

// FUNCTION: 0x00636F50
bool CCParty::HandleMessage_ApplyPartyPickerChangesMessage(void* message)
{
    CCModule* mod = g_clientExoApp->GetModule();
    unsigned int a3 = mod->field_0x4.Get();
    ECBase::ECDynArray<PartyPickerEntry*>* list = this->partyPickerList.GetAddress_0xC();
    unsigned int count = list->size();
    unsigned int i = 0;
    unsigned int id;
    int want = 0;
    FollowerInfo* f = 0;
    int state = 0;
    CScriptEvent* ev = 0;
    AIMaster* am = 0;
    for (; i < count; ++i) {
            id = (*list)[i]->id.Get();
            want = (*list)[i]->wantState.Get();
            f = &this->followerStates[id];
            state = f->state;
            if (want != state && g_clientExoApp->GetCreatureById(id) != 0) {
                if (want == 1) {
                    if (state == 2) {
                        ev = new CScriptEvent();
                        ev->creator = (unsigned int)a3;
                        ev->SetObject(0, id);
                        ev->type = 0x42;
                        am = g_clientExoApp->aiMaster;
                        am->AddEventDeltaTime(0, 0, (int)a3, (int)a3, 10, (int)ev);
                    }
                } else if (want == 2 && state == 1) {
                    ev = new CScriptEvent();
                    ev->creator = (unsigned int)a3;
                    ev->SetObject(0, id);
                    ev->type = 0x43;
                    am = g_clientExoApp->aiMaster;
                    am->AddEventDeltaTime(0, 0, (int)a3, (int)a3, 10, (int)ev);
                }
            }
    }
    this->ClearPartyPickerList();
    ev = new CScriptEvent();
    ev->creator = (unsigned int)a3;
    ev->type = 0x47;
    am = g_clientExoApp->aiMaster;
    am->AddEventDeltaTime(0, 0, (int)a3, (int)a3, 10, (int)ev);
    return true;
}
