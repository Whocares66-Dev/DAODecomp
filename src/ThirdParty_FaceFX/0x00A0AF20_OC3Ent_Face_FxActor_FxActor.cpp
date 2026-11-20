namespace OC3Ent { namespace Face {
class FxName { public: int value; FxName():value(0) {} ~FxName(); }; extern FxName DAT_00C4BD48, DAT_00C4BD5C;
class FxObject { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); };
class FxNamedObject : public FxObject { public: int unk4; FxNamedObject(); ~FxNamedObject(); void FUN_00A12D10(const FxName&); };
class FxMasterBoneList { public: int data[4]; FxMasterBoneList(); ~FxMasterBoneList(); };
class FxFaceGraph { public: int data[8]; FxFaceGraph(); ~FxFaceGraph(); };
class FxAnimGroup : public FxNamedObject { public: int data[3]; FxAnimGroup(); ~FxAnimGroup(); };
class FxPhonemeMap { public: FxPhonemeMap(); ~FxPhonemeMap(); };
template<class T> class FxArray { public: T* data; unsigned size, capacity; FxArray():data(0),size(0),capacity(0) {} ~FxArray(); };
} }
struct FUN_00A1BE10_Type { char data[0x601c]; FUN_00A1BE10_Type(); ~FUN_00A1BE10_Type(); };
namespace OC3Ent { namespace Face {

class FxActor : public FxNamedObject { public:
 char unk8, unk9; char padA[2]; FxMasterBoneList bones; FxFaceGraph graph; FUN_00A1BE10_Type unk3C; FxAnimGroup group;
 FxArray<int> a, b; FxName unk6084; FxPhonemeMap map;
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); FxActor();
};
} }
// FUNCTION: 0x00A0AF20
OC3Ent::Face::FxActor::FxActor() : unk8(0), unk9(0) { FUN_00A12D10(DAT_00C4BD48); group.FUN_00A12D10(DAT_00C4BD5C); }


