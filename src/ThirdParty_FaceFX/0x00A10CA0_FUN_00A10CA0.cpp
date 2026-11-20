struct FxName;
void __fastcall FUN_00A0CCF0(FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
class FxName { public: ~FxName(); };
class FxObject { public: virtual ~FxObject(); };
class FxNamedObject : public FxObject { public: FxName name; virtual ~FxNamedObject(); };
struct FxArray {
 void* data; int size; int count;
 ~FxArray() { FxFree(data, size); data = 0; count = 0; size = 0; }
};
struct FxNameArray {
 ::FxName* data; int size; int count;
 ~FxNameArray() { FUN_00A0CCF0(&data); }
};
class FxLinkFn : public FxNamedObject {
 public: FxArray unk08; FxNameArray unk14; virtual ~FxLinkFn();
};
} }
// Destroys the link function and its arrays.
// FUNCTION: 0x00A10CA0
OC3Ent::Face::FxLinkFn::~FxLinkFn() {}
