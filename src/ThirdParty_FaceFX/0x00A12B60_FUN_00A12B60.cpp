struct FaceFXRefCount { int unk0; int count; };
struct FaceFXRefObject { FaceFXRefCount* refCount; };
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};
namespace OC3Ent { namespace Face {
class FxObject {
public:
    FxObject();
    virtual ~FxObject();
};
namespace FxName { extern FaceFXRefPtr NullName; }
class FxNamedObject : public FxObject {
public:
    FaceFXRefPtr FxUseAllocator;
    FxNamedObject();
};
}}
// 0x00A08BC0
 
// FUNCTION: 0x00A12B60
OC3Ent::Face::FxNamedObject::FxNamedObject() : FxUseAllocator(OC3Ent::Face::FxName::NullName) {}
