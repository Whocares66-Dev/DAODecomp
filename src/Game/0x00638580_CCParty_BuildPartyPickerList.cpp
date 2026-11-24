// Candidate for 0x00638580 CCParty::BuildPartyPickerList.

#pragma auto_inline(off)
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#undef throw
#pragma auto_inline(on)

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    __forceinline unsigned size() const {return _Myfirst == 0 ? 0 : (unsigned)(_Mylast-_Myfirst);}
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return s_default;
    }
    static T s_default;
};

template <class K, class V>
class ECHashMap {
public:
    __declspec(noalias) V* Find(const K& key);
};
}

class CCCreature;
class TlkString;

namespace SmartData {
template<class T> struct AttributeParam { typedef T Type; };
template<> struct AttributeParam<ECBase::ECString> { typedef const ECBase::ECString& Type; };
template<> struct AttributeParam<TlkString> { typedef const TlkString& Type; };
struct NoMemberLookup;
struct PointerMemberLookup;
struct IndexedPointerMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification, int Size = 16>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(typename AttributeParam<T>::Type v);
    T* GetAddress_0xC();
    int pad[Size / 4 - 1];
};
}
class PartyPickerEntry {
public:
    PartyPickerEntry();
    int pad0[0x58 / 4];
    SmartData::Attribute<unsigned int> objectId;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> tag;
    SmartData::Attribute<int> state;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup> creature;
};

class CCCreature {
public:
    int pad0[0xb8 / 4];
    ECBase::ECString tag;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* AsCreature();
};

#pragma inline_depth(0)
struct LocalString {
    ECBase::ECString text;
    char tail[];
    __forceinline ECBase::ECString& value() { return text; }
    __forceinline LocalString(const ECBase::ECString& s) : text(s) {}
    __forceinline LocalString() {}
    __forceinline ~LocalString() {}
};
class CCModule {
public:
    LocalString GetPartyPicker();
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCCreature* GetCreatureById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};

class GdaTable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetRowCount();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual bool GetString(int row, int col, ECBase::ECString* out);
};

class GdaStore {
public:
    GdaTable* FindTableByName(ECBase::ECString* name);
};

struct CRulesData {
    int pad;
    GdaStore* gdaStore;
};

extern CRulesData* g_rules;
extern CClientExoApp* g_clientExoApp;
extern ECBase::ECString g_partyPickerName;

struct FollowerInfo { int unk0; };

class CCParty {
public:
    char pad0[0x244];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x1c> poolMembers;
    char pad1[0x270 - 0x260];
    SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x1c> partyPickerList;
    char pad2[0x2a8 - 0x28c];
    ECBase::ECHashMap<unsigned int, FollowerInfo> followerStates;
    void ClearPartyPickerList();
    unsigned int GetHero();
    void BuildPartyPickerList();
};

namespace std { template<> __declspec(noalias) void vector<PartyPickerEntry*>::push_back(PartyPickerEntry* const&); }
#pragma inline_depth(0)
// FUNCTION: 0x00638580
void CCParty::BuildPartyPickerList()
{
    bool found;
    CCCreature* creature;
    PartyPickerEntry* slot;
    this->ClearPartyPickerList();
    unsigned int hero = this->GetHero();
    creature = g_clientExoApp->GetCreatureById(hero);
    slot = new PartyPickerEntry();
    PartyPickerEntry* entry = slot;
    if (entry && creature) {
        entry->objectId.Set(hero);
        entry->tag.Set(creature->tag);
        entry->state.Set(7);
        TlkString* nm = creature->name.GetAddress_0xC();
        entry->name.Set(*nm);
        entry->creature.Set(creature);
        ECBase::ECDynArray<PartyPickerEntry*>* list = this->partyPickerList.GetAddress_0xC();
        list->push_back(slot);
    }
    LocalString tableName(g_partyPickerName);
    if (g_clientExoApp->GetModule()) {
        ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
        (tableName.value().*copy)(g_clientExoApp->GetModule()->GetPartyPicker().value());
    }
    GdaStore* store = g_rules->gdaStore;
    GdaTable* table = store->FindTableByName(&tableName.value());
    if (table) {
        int row;
        int count = table->GetRowCount();
        for (row = 0; row < count; row++) {
            LocalString tagBuffer;
            ECBase::ECString& tag = tagBuffer.value();
            if (table->GetString(row, 2, &tag)) {
                ECBase::ECDynArray<unsigned int>* pool = this->poolMembers.GetAddress_0xC();
                unsigned int n = pool->size();
                found = false;
                for (unsigned int i = 0; i < n; i++) {
                    unsigned int id = (*pool)[i];
                    CCCreature* c = g_clientExoApp->GetObjectById(id)->AsCreature();
                    if (c && c->tag == (const ECBase::ECString&)tag) {
                        slot = new PartyPickerEntry();
                        PartyPickerEntry* e = slot;
                        if (e) {
                            found = true;
                            e->objectId.Set(id);
                            e->tag.Set((const ECBase::ECString&)tag);
                            e->state.Set(this->followerStates.Find(id)->unk0);
                            TlkString* nm2 = c->name.GetAddress_0xC();
                            e->name.Set(*nm2);
                            e->creature.Set(c);
                            ECBase::ECDynArray<PartyPickerEntry*>* list2 = this->partyPickerList.GetAddress_0xC();
                            list2->push_back(slot);
                        }
                    }
                }
                if (!found) {
                    slot = new PartyPickerEntry();
                    PartyPickerEntry* e = slot;
                    if (e) {
                        e->objectId.Set((unsigned int)-1);
                        e->tag.Set((const ECBase::ECString&)tag);
                        e->state.Set(0);
                        e->creature.Set((CCCreature*)0);
                        ECBase::ECDynArray<PartyPickerEntry*>* list3 = this->partyPickerList.GetAddress_0xC();
                        list3->push_back(slot);
                    }
                }
            }
        }
    }
    this->partyPickerList.NotifyObservers();
}
