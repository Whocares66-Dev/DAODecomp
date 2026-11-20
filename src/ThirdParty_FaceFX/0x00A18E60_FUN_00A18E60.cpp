class FxNamedObject { public: virtual ~FxNamedObject(); int unk04; FxNamedObject(const FxNamedObject&); };
struct BoneTail { int unk24, unk28, unk2C; };
class FxBone : public FxNamedObject {
public:
 int unk08,unk0C,unk10,unk14,unk18,unk1C,unk20;
 BoneTail tail;
 FxBone(const FxBone& other);
};
struct FxBoneArr { int a, b, c; FxBoneArr(const FxBoneArr& o); };
struct FxBoneData {
 int u30, u34, u38, u3C, u40;
 float u44, u48;
 FxBoneData(const FxBoneData& o) {
  u30 = o.u30; u34 = o.u34; u38 = o.u38; u3C = o.u3C; u40 = o.u40;
  u44 = o.u44; u48 = o.u48;
 }
};
// Copy constructor of a record holding an FxBone, seven plain fields and a member at +0x4C.
class FxBoneRec {
public:
 FxBone bone;
 FxBoneData data;
 FxBoneArr arr;
 FxBoneRec(const FxBoneRec& other);
};
// FUNCTION: 0x00A18E60
FxBoneRec::FxBoneRec(const FxBoneRec& other) : bone(other.bone), data(other.data), arr(other.arr) {
}
