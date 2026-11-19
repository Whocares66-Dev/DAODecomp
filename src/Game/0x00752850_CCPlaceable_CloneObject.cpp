// Candidate for 0x00752850 CCPlaceable::CloneObject. Check: python tools/daocheck.py <this file>

void* operator_new(unsigned int size);

class CCPlaceableBase0 {
public:
    virtual ~CCPlaceableBase0();
    int pad0[(0x18 - 4) / 4];
};

class CCPlaceableCloneHost {
public:
    virtual ~CCPlaceableCloneHost();
    virtual void* CloneObject();
};

class CCPlaceable : public CCPlaceableBase0, public CCPlaceableCloneHost {
public:
    CCPlaceable(const CCPlaceable& source);
    virtual ~CCPlaceable();
    int pad1[(0x6F0 - 0x18 - 4) / 4];
};

// FUNCTION: 0x00752850
void* CCPlaceableCloneHost::CloneObject()
{
    return new CCPlaceable(*(CCPlaceable*)((char*)this - 0x18));
}
