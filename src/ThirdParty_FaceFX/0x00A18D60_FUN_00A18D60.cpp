namespace OC3Ent { namespace Face {
struct FUN_00A18D60_Rotation {
 float w,x,y,z;
 FUN_00A18D60_Rotation(float W,float X,float Y,float Z):w(W),x(X),y(Y),z(Z) {}
 __forceinline FUN_00A18D60_Rotation Inverse() const { return FUN_00A18D60_Rotation(w,-x,-y,-z); }
};
class FxBone {
public:
 virtual ~FxBone();
 int unk04[4]; FUN_00A18D60_Rotation unk14; int unk24[3];
 FxBone(const FxBone&);
};
void* __cdecl FxAlloc(unsigned);
template<class T> struct FxArray {
 T* unk00; unsigned unk04,unk08;
 FxArray(unsigned n=0):unk00(n ? (T*)FxAlloc(n*sizeof(T)) : 0),unk04(n),unk08(0) {}
 ~FxArray();
};
struct FUN_00A18D60 {
 FxBone bone;
 FUN_00A18D60_Rotation unk30;
 int unk40; float unk44,unk48; FxArray<FxBone> unk4C;
 FUN_00A18D60(const FxBone&);
};
}}
using namespace OC3Ent::Face;
// Copies a bone and initializes conjugate rotation and default weights.
// FUNCTION: 0x00A18D60
FUN_00A18D60::FUN_00A18D60(const FxBone& other):bone(other),unk30(other.unk14.Inverse()),unk40(0x7fffffff),unk44(1.0f),unk48(1.0f) {}
