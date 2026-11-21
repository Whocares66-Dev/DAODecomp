extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// CCItem property insertion and observer notification.

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const T& v);
    ~Attribute();
    int pad[4];
};
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> SmartIntAttr;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    bool Contains(const T& v);
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
    int pad[4];
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<SmartIntAttr>, NoMemberLookup, InternalStorage, ObserverNotification> {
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
    void* GetAddress_0xC();
    int pad[6];
};
typedef Attribute<ECBase::ECDynArray<SmartIntAttr>, NoMemberLookup, InternalStorage, ObserverNotification> PropList;
}

class CCItem;
class ItemLocation {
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
    virtual void vf24();
    virtual void vf28(CCItem* item);
};

class CCItem {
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
    virtual void vf24();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    int pad0[(0x4E8 - 4) / 4];
    ItemLocation* location;
    int pad1[(0x680 - 0x4EC) / 4];
    SmartData::PropList properties;
    SmartData::PropList propertyPowers;
    std::vector<unsigned int> propertyEffectIds;
    std::vector<unsigned int> propertyVfxIds;
    bool AddProperty(int propertyId, int power, unsigned int effectId, unsigned int vfxId);
};

// FUNCTION: 0x00756800
bool CCItem::AddProperty(int propertyId, int power, unsigned int effectId, unsigned int vfxId)
{
    bool added = false;
    bool canAdd;
    {
    int raw[4];
    SmartData::SmartIntAttr* a = (SmartData::SmartIntAttr*)raw;
    a->SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(propertyId);
    canAdd = !((ECBase::ECDynArray<SmartData::SmartIntAttr>*)properties.GetAddress_0xC())->Contains(*a);
    a->SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute();
    }
    if (canAdd) {
        {
            SmartData::SmartIntAttr a2(propertyId);
            std::vector<SmartData::SmartIntAttr>* v = (std::vector<SmartData::SmartIntAttr>*)properties.GetAddress_0xC();
            v->push_back(a2);
        }
        properties.NotifyObservers();
        {
            SmartData::SmartIntAttr c(power);
            std::vector<SmartData::SmartIntAttr>* v = (std::vector<SmartData::SmartIntAttr>*)propertyPowers.GetAddress_0xC();
            v->push_back(c);
        }
        propertyPowers.NotifyObservers();
        propertyEffectIds.push_back(effectId);
        propertyVfxIds.push_back(vfxId);
        if (location) {
            // Reload the location after the test without extending temporary lifetimes.
            _ReadWriteBarrier();
            location->vf28(this);
        }
        added = true;
    }
    vf64();
    return added;
}



