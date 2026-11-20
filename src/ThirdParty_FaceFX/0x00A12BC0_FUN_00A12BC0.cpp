namespace OC3Ent { namespace Face {
struct FxName {
    FxName();
    ~FxName();
    void FUN_00A099C0(int*);
};
class FxObject {
public:
    FxObject();
    virtual ~FxObject();
};
class FxNamedObject : public FxObject {
public:
    FxName FxUseAllocator;
    FxNamedObject(int);
};
}}

// FUNCTION: 0x00A12BC0
OC3Ent::Face::FxNamedObject::FxNamedObject(int param)
    : FxObject(), FxUseAllocator()
{
    FxUseAllocator.FUN_00A099C0((int*)(param + 4));
}
