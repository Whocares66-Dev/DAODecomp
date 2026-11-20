namespace OC3Ent { namespace Face {
struct FaceFXRefPtr { void* ptr; FaceFXRefPtr(const FaceFXRefPtr&); };
class FxObject { public: FxObject(); virtual void vf00(); virtual void vf04(); virtual ~FxObject(); virtual void vf0C(); };
class FxNamedObject : public FxObject { public: FaceFXRefPtr FxUseAllocator; FxNamedObject(); };
class FxName { public: int* name; FxName(); ~FxName(); };
class FxAnimGroup : public FxNamedObject { public: int pad[4]; FxAnimGroup(); ~FxAnimGroup(); };
class FxAnimSet : public FxNamedObject { public: FxName name; FxAnimGroup group; int pad[4]; FxAnimSet(); virtual void vf00(); virtual void vf04(); virtual ~FxAnimSet(); virtual void vf0C(); };
}}
// FUNCTION: 0x00A0B560
OC3Ent::Face::FxAnimSet::FxAnimSet() {}
