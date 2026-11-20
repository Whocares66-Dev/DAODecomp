namespace OC3Ent { namespace Face {
class FxNamedObject { public: int unk4; FxNamedObject(int); virtual ~FxNamedObject(); };
class FxBone : public FxNamedObject { public: int unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C; FxBone(int, int*, int*, int*); };
// FUNCTION: 0x00A14910
FxBone::FxBone(int name, int* a, int* b, int* c) : FxNamedObject(name) {
    unk8=a[0]; unkC=a[1]; unk10=a[2]; unk14=b[0]; unk18=b[1]; unk1C=b[2]; unk20=b[3]; unk24=c[0]; unk28=c[1]; unk2C=c[2];
}
}}
