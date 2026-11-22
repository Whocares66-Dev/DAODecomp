// Candidate for 0x007980B0 Equipment::~Equipment.

#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)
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

class ItemLocation {
public:
    virtual ~ItemLocation();
    int ownerId;
};

template<> void Core::VectorBase::VectorRemoveValue<void*>(void** value) throw();

template<class T>
static __forceinline void RemoveRegistryValue(const T& value) throw() {
    DirtyFlaggable::s_registry.VectorRemoveValue<T>(const_cast<T*>(&value));
}

inline DirtyFlaggable::~DirtyFlaggable() {
    RemoveRegistryValue<void*>(this);
}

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
