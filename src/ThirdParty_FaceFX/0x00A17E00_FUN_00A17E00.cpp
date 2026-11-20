namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxName { public: int unk0; FxName(const char*); ~FxName(); };
class FxString { public: void* data; unsigned size, length; FxString(const char*, unsigned); ~FxString() { FxFree(data,size); } };
class FxFaceGraphNodeUserProperty { public: int pad[8]; FxFaceGraphNodeUserProperty(int); ~FxFaceGraphNodeUserProperty(); void FUN_00A12D10(const FxName&); void FUN_00A13350(const FxString&); };
class FxFaceGraphNode { public: virtual ~FxFaceGraphNode(); int pad[12]; };
class FxGenericTargetNode : public FxFaceGraphNode { public: unsigned char unk34; FxGenericTargetNode(); };
class FxMorphTargetNode : public FxGenericTargetNode { public: FxMorphTargetNode(); void FUN_00A14770(const FxFaceGraphNodeUserProperty&); };
// Constructs a morph target node and adds its target name property.
// FUNCTION: 0x00A17E00
FxMorphTargetNode::FxMorphTargetNode() {
    unk34 = 1;
    FxFaceGraphNodeUserProperty property(3);
    { FxName name("Morph Target Name"); property.FUN_00A12D10(name); }
    property.FUN_00A13350(FxString("Target", -1));
    FUN_00A14770(property);
}
}}

