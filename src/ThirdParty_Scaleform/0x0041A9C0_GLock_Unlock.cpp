class GLock {
public:
    int unk0;
    int unk4;
    void* volatile unk8;
    int unkC;
    int unk10;
    void Unlock();
};
void __fastcall FUN_0041A900(long* p);
// FUNCTION: 0x0041A9C0
void GLock::Unlock() {
    if (--unk10 == 0)
        FUN_0041A900((long*)this);
}
