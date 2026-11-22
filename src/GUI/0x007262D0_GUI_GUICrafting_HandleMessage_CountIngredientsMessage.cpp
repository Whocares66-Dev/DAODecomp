#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {


template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* limit;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
    __forceinline const T& checkedElement(unsigned index) const {
        if (index >= size())
            _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline const T& At(unsigned index) const {
        if (index < size())
            return checkedElement(index);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;

template<class T, template<class> class Lookup = NoMemberLookup,
         template<class> class Storage = InternalStorage,
         class Notification = ObserverNotification>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void SetValue(T value);
    T Get() const;

    int unk4, unk8;
    T unkC;
};

template<class T>
class Attribute<ECBase::ECDynArray<T>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    __declspec(noinline) const ECBase::ECDynArray<T>& Get() const { return unkC; }

    int pad0[3];
    ECBase::ECDynArray<T> unkC;
};
}

class ItemLocation {
public:
    int CountByTag(const ECBase::ECString& tag);
};
class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<ItemLocation*> itemLocation;
};
class CCParty {
public:
    int pad0[0x20c / 4];
    Inventory* inventory;
};
class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

class CountIngredientsMessage;

namespace GUI {
class Ingredient {
public:
    char pad0[0x58];
    ECBase::ECString tag;
    char pad74[0xc4 - 0x74];
    SmartData::Attribute<int> attrC4;
    SmartData::Attribute<int> attrD4;
};

class Recipe {
public:
    char pad0[0xb0];
    SmartData::Attribute<ECBase::ECDynArray<Ingredient*>, SmartData::IndexedPointerMemberLookup> list;
    char padCC[0x17c - 0xcc];
    SmartData::Attribute<bool> a17C;
};

class GUICrafting {
public:
    char pad0[0xd0];
    SmartData::Attribute<ECBase::ECDynArray<Recipe*>, SmartData::IndexedPointerMemberLookup> attr0D0;
    bool HandleMessage_CountIngredientsMessage(const CountIngredientsMessage& message);
};
}

// FUNCTION: 0x007262D0
bool GUI::GUICrafting::HandleMessage_CountIngredientsMessage(const CountIngredientsMessage& message)
{
    ItemLocation* inventory = g_clientExoApp->GetParty()->inventory->itemLocation.Get();
    if (!inventory)
        return false;

    for (unsigned i = 0; i < attr0D0.Get().size(); ++i) {
        Recipe* recipe = attr0D0.Get().At(i);
        recipe->a17C.SetValue(true);
        for (unsigned j = 0; j < recipe->list.Get().size(); ++j) {
            Ingredient* ingredient = recipe->list.Get().At(j);
            ingredient->attrD4.SetValue(inventory->CountByTag(ingredient->tag));
            if (ingredient->attrD4.Get() < ingredient->attrC4.Get())
                recipe->a17C.SetValue(false);
        }
    }
    return true;
}
