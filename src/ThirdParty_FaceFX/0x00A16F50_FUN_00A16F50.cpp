namespace OC3Ent { namespace Face {
class FxObjectData { public: int unk0, unk4, unk8, unkC, unk10; ~FxObjectData(); };
class FxNamedObject { public: virtual ~FxNamedObject(); int unk4, unk8; };
class FxAnimCurve : public FxNamedObject { public: FxObjectData data; int unk20, unk24; virtual ~FxAnimCurve(); };
}}
namespace OC3Ent { namespace Face {
// FUNCTION: 0x00A16F50
FxAnimCurve::~FxAnimCurve() {}
}}
