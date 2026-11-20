class GFxMovieDefImpl {
public:
    int pad0[7];
    struct {
        int pad0[4];
        struct {
            virtual void vf00();
            virtual void vf04();
            virtual void vf08();
            virtual void vf0C();
            virtual void vf10();
            virtual void vf14();
            virtual void vf18();
            virtual void vf1C();
        } *unk10;
    } *unk1C;
    void FUN_00918570();
};

// Forwards to the virtual function at slot 0x1c.
// FUNCTION: 0x00918570
void GFxMovieDefImpl::FUN_00918570()
{
    unk1C->unk10->vf1C();
}
