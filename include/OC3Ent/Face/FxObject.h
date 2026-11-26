#pragma once
// OC3Ent::Face::FxObject: FaceFX's root object: a vftable of four slots (scalar deleting destructor at slot 2,
// 0x00A12AF0), no data of its own.
namespace OC3Ent {
namespace Face {
class FxArchive;
class FxClass;
class FxUseAllocator {
public:
};
class FxObject : public FxUseAllocator {
public:
    virtual FxClass* vf00();
    virtual void vf04();
    virtual ~FxObject();  // 0x00A12AF0
    virtual void Serialize(FxArchive& arc);  // 0x00A12A20
};
}
}
