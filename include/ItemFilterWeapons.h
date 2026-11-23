#pragma once

#include "ItemFilter.h"
#include "ItemFilterAccessories.h"  // Provides the inline ItemFilter constructor.

class ItemFilterWeapons : public ItemFilter {
public:
    virtual bool Accept(void* item);  // override slot 1, matched, 0x0080E010
};
