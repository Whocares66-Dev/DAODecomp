namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); class FxName { public: ~FxName(); }; class FxObject { public: virtual ~FxObject(); }; class FxNamedObject : public FxObject { public: FxName name; virtual ~FxNamedObject(); }; } }
struct Array;
void __fastcall FUN_00A14080(Array*);
void __fastcall FUN_00A140E0(void*);
struct Array { void* data; unsigned capacity, size; ~Array() { FUN_00A14080(this); } };
struct Array2 { void* data; unsigned capacity, size; ~Array2() { FUN_00A140E0(this); } };
struct Array3 { void* data; unsigned capacity, size; ~Array3() { OC3Ent::Face::FxFree(data, capacity * 4); data=0; size=0; capacity=0; } };
namespace OC3Ent { namespace Face {
class FxFaceGraphNode : public FxNamedObject { public: int pad[5]; Array a; Array3 b; int pad34; Array2 c; virtual ~FxFaceGraphNode(); };
} }
// Destroys the node's arrays and base object.
// FUNCTION: 0x00A14680
OC3Ent::Face::FxFaceGraphNode::~FxFaceGraphNode() {}
