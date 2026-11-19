// Candidate for 0x004EB9F0 EC::WDObject::WDObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class WDObject {
public:
    WDObject(int id);
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void DecrementRefCount();
    virtual void vf10();
    virtual ~WDObject();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool HasId(int id);
    virtual bool IsIdLessThan(void* other);
    virtual void GetTypeName(void* outString);

    int unk4;
    int unk8;
};
}

// FUNCTION: 0x004EB9F0
EC::WDObject::WDObject(int id)
{
    unk8 = 1;
    unk4 = id;
}
