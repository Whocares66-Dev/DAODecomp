struct FaceFXRefObject;
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
namespace OC3Ent { namespace Face {
class FxUseAllocator { public: int unk0; FxUseAllocator(const FxUseAllocator&); };
class FxObject { public: virtual ~FxObject(); FxObject(const FxObject&) {} };
template<class T> class FxArray { public: T* unk0; unsigned unk4, unk8; FxArray(const FxArray&); ~FxArray(); };
class FxFaceGraphNodeLink : public FxObject, public FxUseAllocator {
public:
 FaceFXRefPtr unk08; int unk0C; FaceFXRefPtr unk10; int unk14; FxArray<float> unk18;
 FxFaceGraphNodeLink(const FxFaceGraphNodeLink&);
};
// Copies the link's names, values, and data.
// FUNCTION: 0x00A12F50
FxFaceGraphNodeLink::FxFaceGraphNodeLink(const FxFaceGraphNodeLink& other)
 : FxObject(other), FxUseAllocator(other), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10), unk14(other.unk14), unk18(other.unk18) {}
} }
