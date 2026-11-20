struct InitVisitor {
    void* unk0;
    void* unk4;
    struct {
        char pad[0x6c];
        struct {
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4(void*, void*, void*, bool*);
        } target;
    } *unk8;
    void FUN_00965020(void*, void*, void*);
};
// Forwards the visited member to the owner's visitor with a false flag.
// FUNCTION: 0x00965020
void InitVisitor::FUN_00965020(void* a, void* b, void* c) {
    bool flag = false;
    unk8->target.v4(unk4, a, b, &flag);
}
