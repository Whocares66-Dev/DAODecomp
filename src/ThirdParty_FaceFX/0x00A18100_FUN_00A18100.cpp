namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxName { int data; public: FxName(const char*); ~FxName(); };
class FxString { public: void* data; unsigned size, length; FxString(const char*, unsigned); ~FxString() { FxFree(data,size); } };
class FxFaceGraphNodeUserProperty { int pad[8]; public: FxFaceGraphNodeUserProperty(int); ~FxFaceGraphNodeUserProperty(); void FUN_00A12D10(const FxName&); void FUN_00A13350(const FxString&); void FUN_00A132F0(int); };
class FxGenericTargetNode { public: FxGenericTargetNode(); virtual ~FxGenericTargetNode(); int pad[12]; unsigned char unk34; void FUN_00A14770(const FxFaceGraphNodeUserProperty&); };
class FxEmotionsWeightNode : public FxGenericTargetNode { public: FxEmotionsWeightNode(); virtual ~FxEmotionsWeightNode(); };
}}
// Initializes the three material and mesh properties.
// FUNCTION: 0x00A18100
OC3Ent::Face::FxEmotionsWeightNode::FxEmotionsWeightNode() {
    unk34 = 1;
    FxFaceGraphNodeUserProperty mesh(3);
    { FxName name("Mesh node name"); mesh.FUN_00A12D10(name); }
    mesh.FUN_00A13350(FxString("FaceM1", -1));
    FUN_00A14770(mesh);
    FxFaceGraphNodeUserProperty material(3);
    { FxName name("Material parameter name"); material.FUN_00A12D10(name); }
    material.FUN_00A13350(FxString("mml_fEmotionsMapWeight", -1));
    FUN_00A14770(material);
    FxFaceGraphNodeUserProperty index(0);
    { FxName name("Material parameter index"); index.FUN_00A12D10(name); }
    index.FUN_00A132F0(-1);
    FUN_00A14770(index);
}

