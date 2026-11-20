namespace OC3Ent { namespace Face {
struct FxRefObject {
    virtual ~FxRefObject();
    int unk04;
};
void FxFree(void*, void*);
struct FxRefString : FxRefObject {
    void* unk08;
    void* unk0C;
    int unk10;
    ~FxRefString();
};
}}

// FUNCTION: 0x00A0FF50
OC3Ent::Face::FxRefString::~FxRefString() {
    OC3Ent::Face::FxFree(unk08, unk0C);
    unk08 = 0;
    unk10 = 0;
    unk0C = 0;
}
