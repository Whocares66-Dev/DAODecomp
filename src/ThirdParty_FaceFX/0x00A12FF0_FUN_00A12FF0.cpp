namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxObject { public: virtual ~FxObject(); int unk04; };
class FxName { public: ~FxName(); int unk00, unk04; };
class FxFaceGraphNodeLink : public FxObject {
public:
    FxName unk08, unk10;
    float* unk18;
    unsigned unk1C, unk20;
    ~FxFaceGraphNodeLink();
};
// Releases the link's allocated data and destroys its names.
// FUNCTION: 0x00A12FF0
FxFaceGraphNodeLink::~FxFaceGraphNodeLink() {
    FxFree(unk18, unk1C * 4);
    unk18 = 0;
    unk20 = 0;
    unk1C = 0;
}
} }
