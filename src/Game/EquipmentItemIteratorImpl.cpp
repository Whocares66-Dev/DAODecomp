#include "EquipmentItemIteratorImpl.h"

#include "ECBase/ECDynArray.h"

void __cdecl _invalid_parameter_noinfo();

static __forceinline ItemLocation *EqSet0Arg(Equipment *eq)
{
    if (eq->weaponSets.RawFirstRef() != 0)
    {
        int cnt = (eq->weaponSets.RawLastRef() - eq->weaponSets.RawFirstRef());
        if (cnt != 0)
        {
            if (!((unsigned)cnt > 0))
                _invalid_parameter_noinfo();
            return (ItemLocation *)eq->weaponSets.RawFirstRef();
        }
    }
    return (ItemLocation *)&ECBase::ECDynArray<EquipmentSet>::s_default;
}

static __forceinline ItemLocation *EqSet1Arg(Equipment *eq)
{
    EquipmentSet *b = eq->weaponSets.RawFirstRef();
    if (b && (unsigned)(eq->weaponSets.RawLastRef() - b) > 1)
    {
        unsigned n = eq->weaponSets.RawLastRef() - b;
        if (!(1 < n))
            _invalid_parameter_noinfo();
        return (ItemLocation *)(eq->weaponSets.RawFirstRef() + 1);
    }
    return (ItemLocation *)&ECBase::ECDynArray<EquipmentSet>::s_default;
}

// From
// src/Game/0x00797110_EquipmentItemIteratorImpl_EquipmentItemIteratorImpl.cpp
// FUNCTION: 0x00797110
EquipmentItemIteratorImpl::~EquipmentItemIteratorImpl()
{
}

// From src/Game/0x00797180_EquipmentItemIteratorImpl_IsValid.cpp
// FUNCTION: 0x00797180
int EquipmentItemIteratorImpl::IsValid()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
        goto found;
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
        goto found;
    p = set1;
    if (p == 0)
        goto notfound;
    if (!(unsigned char)p->IsValid())
        goto notfound;
    goto found;
notfound:
    return 0;
found:
    return 1;
}

// From src/Game/0x007971D0_EquipmentItemIteratorImpl_Current.cpp
// FUNCTION: 0x007971D0
CCItem *EquipmentItemIteratorImpl::Current()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = liveSlots;
        if (p == 0)
        {
            return 0;
        }
        return p->Current();
    }
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set0;
        if (p == 0)
        {
            return 0;
        }
        return p->Current();
    }
    p = set1;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set1;
        if (p != 0)
        {
            return p->Current();
        }
    }
    return 0;
}

// From src/Game/0x00797240_EquipmentItemIteratorImpl_CurrentId.cpp
// FUNCTION: 0x00797240
int EquipmentItemIteratorImpl::CurrentId()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = liveSlots;
        if (p == 0)
        {
            return -1;
        }
        return p->CurrentId();
    }
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set0;
        if (p == 0)
        {
            return -1;
        }
        return p->CurrentId();
    }
    p = set1;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set1;
        if (p != 0)
        {
            return p->CurrentId();
        }
    }
    return -1;
}

// From src/Game/0x007972B0_EquipmentItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007972B0
ItemLocationKey EquipmentItemIteratorImpl::CurrentLocation()
{
    int storage[6];
    ItemLocationKey *temp = (ItemLocationKey *)storage;
    int slot;
    if (liveSlots.IsValid())
    {
        slot = liveSlots.CurrentLocation(temp)->slot;
    }
    else if (set0.IsValid())
    {
        ItemLocationKeySlotSet ss;
        ss.slot = set0.CurrentLocation(temp)->slot;
        ss.set = 0;
        return ItemLocationKey((__int64)0, ss);
    }
    else if (set1.IsValid())
    {
        ItemLocationKeySlotSet ss;
        ss.slot = set1.CurrentLocation(temp)->slot;
        ss.set = 1;
        return ItemLocationKey((__int64)0, ss);
    }
    else
    {
        slot = 0xff;
    }
    ItemLocationKeySlotSet ss;
    ss.slot = slot;
    ss.set = -1;
    return ItemLocationKey((__int64)0, ss);
}

// From
// src/Game/0x00797510_EquipmentItemIteratorImpl_EquipmentItemIteratorImpl.cpp
// FUNCTION: 0x00797510
EquipmentItemIteratorImpl::EquipmentItemIteratorImpl(Equipment *eq)
    : liveSlots((ItemLocation *)(&eq->slots)), set0(EqSet0Arg(eq)), set1(EqSet1Arg(eq))
{
}

// From src/Game/0x007975F0_EquipmentItemIteratorImpl_Next.cpp
// FUNCTION: 0x007975F0
void EquipmentItemIteratorImpl::Next()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = liveSlots;
        if (p == 0)
        {
            return;
        }
        p->Next();
        return;
    }
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set0;
        if (p == 0)
        {
            return;
        }
        p->Next();
        return;
    }
    p = set1;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set1;
        if (p != 0)
        {
            p->Next();
        }
        return;
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EquipmentItemIteratorImpl::Previous()
{
}
