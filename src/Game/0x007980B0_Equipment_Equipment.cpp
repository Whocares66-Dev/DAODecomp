// Candidate for 0x007980B0 Equipment::~Equipment.

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

namespace std {
template<class T>
class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class EquipmentSet;

class SlotItemLocation {
public:
    ~SlotItemLocation();
    int pad[8];
};

class Core {
public:
    template<class T> bool VectorRemoveValue(const T& value) throw();
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    int ownerId;
};

class DirtyFlaggable {
public:
    static Core s_registry;
    virtual ~DirtyFlaggable() {
        s_registry.VectorRemoveValue<void*>(this);
    }
    virtual void vf04();
    unsigned char dirty;
};

class Equipment : public ItemLocation, public DirtyFlaggable {
public:
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activeWeaponSet;
    void* owner;
    SlotItemLocation slots;
    std::vector<EquipmentSet> weaponSets;
    unsigned char switching;
    virtual ~Equipment();
};

// FUNCTION: 0x007980B0
Equipment::~Equipment() {}
