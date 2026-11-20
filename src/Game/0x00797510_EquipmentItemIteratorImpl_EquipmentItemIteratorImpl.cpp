class ItemContainer;
class EquipmentSet {
public:
    int pad[8];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class Equipment {
public:
    int pad0[9];
    int pad1[9];
    EquipmentSet* begin;
    EquipmentSet* end;
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    void* handle;
};

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl() {}
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    virtual void* Current() = 0;
    virtual int CurrentId() = 0;
    virtual void* CurrentLocation(void* outRecord) = 0;
};

void __cdecl _invalid_parameter_noinfo();

class EquipmentItemIteratorImpl : public ItemIteratorImpl {
public:
    EquipmentItemIteratorImpl(Equipment* eq);
    virtual ~EquipmentItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual void* Current();
    virtual int CurrentId();
    virtual void* CurrentLocation(void* outRecord);
    ItemIteratorHandle liveSlots;
    ItemIteratorHandle set0;
    ItemIteratorHandle set1;
};

static __forceinline ItemContainer* EqSet0Arg(Equipment* eq)
{
    if (eq->begin != 0) {
        int cnt = (eq->end - eq->begin);
        if (cnt != 0) {
            if (!((unsigned)cnt > 0))
                _invalid_parameter_noinfo();
            return (ItemContainer*)eq->begin;
        }
    }
    return (ItemContainer*)&ECBase::ECDynArray<EquipmentSet>::s_default;
}

static __forceinline ItemContainer* EqSet1Arg(Equipment* eq)
{
    EquipmentSet* b = eq->begin;
    if (b && (unsigned)(eq->end - b) > 1) {
        unsigned n = eq->end - b;
        if (!(1 < n))
            _invalid_parameter_noinfo();
        return (ItemContainer*)(eq->begin + 1);
    }
    return (ItemContainer*)&ECBase::ECDynArray<EquipmentSet>::s_default;
}

// FUNCTION: 0x00797510
EquipmentItemIteratorImpl::EquipmentItemIteratorImpl(Equipment* eq)
    : liveSlots((ItemContainer*)(eq->pad1)),
      set0(EqSet0Arg(eq)),
      set1(EqSet1Arg(eq))
{
}

