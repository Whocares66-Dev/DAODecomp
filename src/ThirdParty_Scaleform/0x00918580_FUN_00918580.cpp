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
            virtual void vf20();
            virtual void vf24();
            virtual void vf28();
            virtual void vf2C();
            virtual void vf30();
            virtual void vf34();
            virtual void vf38();
        } *unk10;
    } *unk1C;
    void FUN_00918580();
};

// Forwards to the virtual function at slot 0x38.
// FUNCTION: 0x00918580
void GFxMovieDefImpl::FUN_00918580()
{
    unk1C->unk10->vf38();
}
