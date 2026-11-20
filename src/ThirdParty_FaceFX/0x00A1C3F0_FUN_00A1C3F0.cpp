namespace OC3Ent { namespace Face {
class FxArchiveStoreMemoryNoCopy {
public:
    virtual void vfunction0();
    virtual bool vfunction1();
    unsigned int unk4;
    int pad8;
    int unkC;
};
}}
// FUNCTION: 0x00A1C3F0
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction1() {
    if (unkC != 0 && unk4 > 0) return true;
    return false;
}


