namespace OC3Ent { namespace Face {
class FxObject { public: virtual ~FxObject(); FxObject(); };
class FxRefObject : public FxObject { public: int FxUseAllocator; FxRefObject(); };
} }
// FUNCTION: 0x00A17C00
OC3Ent::Face::FxRefObject::FxRefObject() : FxObject(), FxUseAllocator(0) {}
