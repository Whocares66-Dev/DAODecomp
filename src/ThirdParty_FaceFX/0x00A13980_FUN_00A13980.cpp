namespace OC3Ent { namespace Face {
class FxNamedObject { public: virtual ~FxNamedObject(); int unk04; FxNamedObject(const FxNamedObject&); FxNamedObject(int); };
struct FxUserPropertyData { int unk14[8]; FxUserPropertyData& operator=(const FxUserPropertyData&); };
class FxFaceGraphNodeUserProperty : public FxNamedObject {
public:
 int unk08, unk0C; float unk10; FxUserPropertyData unk14;
 FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty&);
};
// FUNCTION: 0x00A13980
FxFaceGraphNodeUserProperty::FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty& other) : FxNamedObject(other) {
 unk08=other.unk08; unk0C=other.unk0C; unk10=other.unk10; unk14=other.unk14;
}
}}
