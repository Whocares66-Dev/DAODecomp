namespace OC3Ent { namespace Face {
void* FxAlloc(unsigned);
class FxBone {
public:
    FxBone();
    ~FxBone();
    int pad0[12];
};
}}
template<class T> struct FxArray {
    T* data;
    unsigned capacity, size;
    FxArray(unsigned n = 0) : data(n ? (T*)OC3Ent::Face::FxAlloc(n * sizeof(T)) : 0), capacity(n), size(0) {}
    ~FxArray();
};
// Four-float transform value; source type name is unknown.
struct FUN_00A18EF0_Rotation {
    float unk0, unk4, unk8, unkC;
    FUN_00A18EF0_Rotation() : unk0(1.0f), unk4(0.0f), unk8(0.0f), unkC(0.0f) {}
};
// Opaque record type: the caller constructs this 0x58-byte object in place.
struct FUN_00A18EF0_Record {
    OC3Ent::Face::FxBone bone;
    FUN_00A18EF0_Rotation unk30;
    int unk40;
    float unk44, unk48;
    FxArray<OC3Ent::Face::FxBone> unk4C;
    FUN_00A18EF0_Record();
};
// Constructs a bone record with identity rotation, unit weights and an empty array.
// FUNCTION: 0x00A18EF0 FUN_00A18EF0_Record::FUN_00A18EF0_Record
FUN_00A18EF0_Record::FUN_00A18EF0_Record()
    : unk30(),
      unk40(0x7fffffff), unk44(1.0f), unk48(1.0f),
      unk4C()
{
}
