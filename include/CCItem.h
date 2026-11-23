#pragma once
// CCItem: RTTI bases CCObject (+0) and CItem (+0x440); sizeof 0x700 (structs.csv: operator new(0x700) in
// CreateFromTemplate, 0x00757ED5). CItem's baseItemRow is CCItem+0x464 (structs.csv's baseItem).
#include "CCObject.h"
#include "CItem.h"

class CCItem : public CCObject, public CItem {
public:
    int GetRequirementCount();

    char pad_04A8[0x700 - 0x440 - sizeof(CItem)];  // +0x4A8 own members, not yet declared (structs.csv lists them)
};

typedef char CCItem_CItem_at_0x440[sizeof(CCObject) == 0x440 ? 1 : -1];
typedef char CCItem_size_0x700[sizeof(CCItem) == 0x700 ? 1 : -1];
