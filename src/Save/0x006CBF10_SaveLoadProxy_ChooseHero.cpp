extern "C" void __cdecl _invalid_parameter_noinfo();
#include "LocString.h"

namespace ECBase { typedef ECBase::ECString ECString; }

namespace ECBase {
template<class T> class ECDynArray {
public:
    struct Bounds {
        T* first;
        T* last;
    };

    int unk0;
    Bounds storage;
    static T s_default;

    __forceinline unsigned GetCount(const Bounds& range) const {
        return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
    }

    __forceinline unsigned GetCount(T* begin) const {
        return begin == 0 ? 0 : static_cast<unsigned>(storage.last - begin);
    }

    __forceinline T& ElementAt(unsigned index, T* begin) {
        if (!(index < GetCount(begin)))
            _invalid_parameter_noinfo();
        return storage.first[index];
    }

    __forceinline T& At(unsigned index, T* begin) {
        if (begin && index < GetCount(begin))
            return ElementAt(index, begin);
        return s_default;
    }
};
}

class CCParty {
public:
    unsigned int GetHero();
};

class SaveGame {
public:
    char pad0[0x18];
    ECBase::ECString characterFolderName;
};

class CCObject;

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    CCObject* GetObjectById(unsigned int id);
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, template<class> class Lookup = NoMemberLookup,
         class Storage = InternalStorage, class Notification = ObserverNotification>
class Attribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(const T& source);
    T* Get();

    struct Metadata {
        int unk4;
        int unk8;
    } metadata;
    T value;

    __forceinline T* ValuePointer() { return this ? &value : 0; }
    __forceinline const Metadata* ObserverData() const { return this ? &metadata : 0; }
};
}

typedef SmartData::Attribute<ECBase::ECString> StringAttribute;

class HeroInfo {
public:
    int pad0[0x70/4];
    StringAttribute unk70;
    ECBase::ECString unk98;
};
class CCObject {
public:
    int pad0[0xd4/4];
    SmartData::Attribute<LocString> nameAttribute;
};

class SaveLoadProxy {
public:
    void ChooseHero();
    char pad0[0xbc];
    StringAttribute strBC;
    StringAttribute strE4;
    char pad10C[0x44];
    SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup> list150;
};

// FUNCTION: 0x006CBF10
void SaveLoadProxy::ChooseHero()
{
    ECBase::ECDynArray<HeroInfo*>* heroes = list150.Get();
    if (heroes->GetCount(heroes->storage) != 0) {
        StringAttribute* source = &heroes->At(0, heroes->storage.first)->unk70;
        strBC.value = *source->ValuePointer();
        strBC.metadata.unk8 = source->ObserverData()->unk8;
        strE4.Set(heroes->At(0, heroes->storage.first)->unk98);
    }
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        CClientExoApp* app = g_clientExoApp;
        CCObject* obj = app->GetObjectById(party->GetHero());
        if (obj != 0) {
            const ECBase::ECString* name = obj->nameAttribute.Get()->GetText();
            strBC.Set(*name);
            strE4.Set(g_clientExoApp->saveGame->characterFolderName);
        }
    }
}


