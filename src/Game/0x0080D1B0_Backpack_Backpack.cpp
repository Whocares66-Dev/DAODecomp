// Candidate for 0x0080D1B0 Backpack::~Backpack. Check: python tools/daocheck.py <this file>

#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)
inline DirtyFlaggable::~DirtyFlaggable() throw()
{
    void* const value = this;
    s_registry.VectorRemoveValue(&value);
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    int ownerId;
};

class ListItemLocation : public ItemLocation {
public:
    virtual ~ListItemLocation();
    int pad2[0x10];
};

class Backpack : public ListItemLocation, public DirtyFlaggable {
public:
    virtual ~Backpack();
};

// FUNCTION: 0x0080D1B0
Backpack::~Backpack()
{
}
