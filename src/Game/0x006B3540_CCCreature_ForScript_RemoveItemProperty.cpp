// Candidate for 0x006B3540 CCCreature::ForScript_RemoveItemProperty.

#include <vector>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
    class NoMemberLookup {};
    class InternalStorage {};
    class ObserverNotification { public: virtual ~ObserverNotification(); };
    template<class T, class L, class S, class N> class Attribute;
    template<class T, class L, class S, class N>
    class Attribute : public IAttribute, public ObserverNotification {
    public:
        __declspec(noinline) Attribute(const int& v) throw();
        virtual ~Attribute() throw();
        virtual void* FindMember(unsigned int token);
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
        virtual void Set(int value);
        int Get();
        int unk08;
        int value;
    };
    template<> inline __declspec(noinline)
    Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification>::Attribute(const int& v) throw() {
        value = v;
        unk08 = 0;
    }
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUInt;

namespace std {
    template<> void vector<AttrUInt>::_Tidy();
}

namespace ECBase {
    template<class T>
    class ECDynArray : public std::vector<AttrUInt> {
    public:
        ECDynArray(const ECDynArray& source);
        ~ECDynArray() {}
        unsigned int IndexOf(const AttrInt& value) throw();
    };
}

class CCCreature;

class CCItem {
public:
    char pad0[0x680];
    Stub props;   // 0x680
    bool IsCurrentVfxProperty(int propertyId);
    void RemovePropertyEffects(CCCreature* creature, unsigned int index);
    void RemoveProperty(int propertyId);
    bool ApplyLastOnHitPropertyVfx(CCItem* outer_item);
};

class CCCreature {
public:
    void ForScript_RemoveItemProperty(CCItem* item, unsigned int propertyId);
};

// FUNCTION: 0x006B3540
void CCCreature::ForScript_RemoveItemProperty(CCItem* self, unsigned int propertyId)
{
    unsigned int index;
    CCItem* item = self;
    ECBase::ECDynArray<AttrInt> list(*(ECBase::ECDynArray<AttrInt>*)item->props.GetAddress_0xC());
    {
        AttrInt attr(*(int*)&(self = (CCItem*)propertyId));
        index = ((ECBase::ECDynArray<AttrUInt>*)&list)->IndexOf(attr);
    }
    if (index != 0xffffffff)
    {
        *(bool*)&self = item->IsCurrentVfxProperty(propertyId);
        item->RemovePropertyEffects(this, index);
        item->RemoveProperty(propertyId);
        if (*(bool*)&self)
        {
            item->ApplyLastOnHitPropertyVfx(item);
        }
    }
}
