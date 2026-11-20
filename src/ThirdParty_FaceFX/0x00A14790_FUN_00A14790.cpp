namespace OC3Ent { namespace Face {
class FxDataContainer { public: FxDataContainer(); int unk0; };
class FxNamedObject { public: FxNamedObject(); virtual ~FxNamedObject(); int unk4; };
class FxFaceGraphNode : public FxNamedObject, public FxDataContainer {
public:

    bool unkC; float unk10, unk14; int unk18, unk1C, unk20, unk24, unk28, unk2C, unk30; bool unk34; int unk38, unk3C, unk40;
    FxFaceGraphNode();
};
}}
using namespace OC3Ent::Face;
// Initializes a face graph node and its default values.
// FUNCTION: 0x00A14790
FxFaceGraphNode::FxFaceGraphNode() : unk10(0.0f) {
    unkC = false; unk14 = 1.0f; unk18 = 0; unk1C = 0; unk20 = 0; unk24 = 0; unk28 = 0; unk2C = 0; unk30 = 0; unk34 = true; unk38 = 0; unk3C = 0; unk40 = 0;
}



