struct FaceFXRefCount { int unk0; int count; };
struct FaceFXRefObject { FaceFXRefCount* refCount; };
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
namespace OC3Ent { namespace Face {
class FxName { public: static FaceFXRefPtr NullName; };
class FxObject { public: FxObject(); virtual ~FxObject(); };
class FxUseAllocator { public: FxUseAllocator(); int unk0; };
class FxFaceGraphNodeLink : public FxObject, public FxUseAllocator {
public:

    FaceFXRefPtr unk08;
    int unk0C;
    FaceFXRefPtr unk10;
    int unk14;
    float* unk18;
    unsigned unk1C, unk20;
    FxFaceGraphNodeLink();
};
// Initializes a face graph node link with empty names and no data.
// FUNCTION: 0x00A13100
FxFaceGraphNodeLink::FxFaceGraphNodeLink() : unk08(FxName::NullName), unk0C(0), unk10(FxName::NullName), unk14(-1), unk18(0), unk1C(0), unk20(0) {}
} }

