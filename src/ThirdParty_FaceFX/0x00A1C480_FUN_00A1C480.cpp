namespace OC3Ent { namespace Face {
class FxArchiveStoreMemoryNoCopy {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(int);
    void FUN_00A1C480();
};
} }

// Calls the archive store's virtual operation with zero.
// FUNCTION: 0x00A1C480
void OC3Ent::Face::FxArchiveStoreMemoryNoCopy::FUN_00A1C480()
{
    vf24(0);
}
