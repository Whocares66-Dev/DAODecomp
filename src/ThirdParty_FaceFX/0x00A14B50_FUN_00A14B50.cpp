class FxNamedObject { public: virtual ~FxNamedObject(); int unk04; FxNamedObject(const FxNamedObject&); };
struct BoneTail { int unk24, unk28, unk2C; };
class FxBone : public FxNamedObject {
public:
 int unk08,unk0C,unk10,unk14,unk18,unk1C,unk20;
 BoneTail tail;
 FxBone(const FxBone& other);
};
// FUNCTION: 0x00A14B50
FxBone::FxBone(const FxBone& other) : FxNamedObject(other) {
 unk08=other.unk08; unk0C=other.unk0C; unk10=other.unk10; unk14=other.unk14;
 unk18=other.unk18; unk1C=other.unk1C; unk20=other.unk20;
 tail = other.tail;
}



