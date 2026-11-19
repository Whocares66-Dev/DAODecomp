// Candidate for 0x0080D1B0 Backpack::~Backpack. Check: python tools/daocheck.py <this file>

class Core {
public:
    void VectorRemoveValue(void* const& value);
};

class DirtyFlaggable {
public:
    static Core s_registry;
    virtual ~DirtyFlaggable() throw() {
        s_registry.VectorRemoveValue(this);
    }
    virtual void vf04();
};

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
