// Candidate for 0x006B3540 CCCreature::ForScript_RemoveItemProperty.

namespace SmartData {
    class NoMemberLookup {};
    class InternalStorage {};
    class ObserverNotification { public: virtual ~ObserverNotification(); };
    template<class T, class L, class S, class N> class Attribute;
    class IAttribute {
    public:
        IAttribute(const int& v) throw();
        virtual ~IAttribute() throw();
    };
    template<class T, class L, class S, class N>
    class Attribute : public IAttribute, public ObserverNotification {
    public:
        __declspec(noinline) Attribute(const int& v) throw();
        virtual ~Attribute() throw();
        virtual void Set(int value);
        int Get();
        int unk08;
        int value;
    };
    inline IAttribute::IAttribute(const int& v) throw() {
        Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification>* self =
            (Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification>*)this;
        self->value = v;
        self->unk08 = 0;
    }
    template<> __declspec(noinline)
    Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification>::Attribute(const int& v) throw() : IAttribute(v) {}
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUInt;

namespace std {
    template<class T>
    class vector {
    public:
        void _Tidy();
    };
}

namespace ECBase {
    template<class T>
    class ECDynArray {
    public:
        ECDynArray(const ECDynArray& source);
        ~ECDynArray() { ((std::vector<AttrUInt>*)this)->_Tidy(); }
        unsigned int IndexOf(const AttrInt& value) throw();
        int pad[4];
    };
}

class Stub {
public:
    ECBase::ECDynArray<AttrInt>* GetAddress_0xC();
};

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
    ECBase::ECDynArray<AttrInt> list(*item->props.GetAddress_0xC());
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
