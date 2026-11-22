// Candidate for 0x00797740 Equipment::CreateIterator.

#include "EquipmentItemIteratorImpl.h"

// FUNCTION: 0x00797740
EquipmentItemIteratorImpl* __fastcall Equipment_CreateIterator(Equipment* equipment, void*)
{
    return new EquipmentItemIteratorImpl(equipment);
}
