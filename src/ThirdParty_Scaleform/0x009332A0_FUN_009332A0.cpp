struct MemberVisitor {
    int unk0;
    struct {
        int unk0[4];
        struct {
            virtual void v0(); virtual void v1(); virtual void v2();
            virtual void v3(); virtual void v4(); virtual void v5();
            virtual void v6(); virtual void v7(); virtual void v8();
            virtual void v9(int, int, unsigned char);
        } unk10;
    } *unk4;
    int unk8;
    void FUN_009332A0(int a, int b, unsigned char flags);
};

// Forwards the visit with its low flag bit set.
// FUNCTION: 0x009332A0
void MemberVisitor::FUN_009332A0(int a, int b, unsigned char flags)
{
    unk4->unk10.v9(unk8, a, flags | 1);
}

