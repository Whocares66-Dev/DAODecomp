struct Buffer {
    void FUN_00985DD0(int a, const wchar_t* source, int count);
    void FUN_0098B960(int, int, int, int);
    void FUN_0098BD20(int, int);
};
struct Obj {
    void FUN_00989F00();
};
struct State {};
void __fastcall FUN_00998C80(State* self);

struct Owner {
    int pad0[4];
    int unk10;
    int pad14;
    int unk18;
    Obj obj;
    int unk20;
    void FUN_00998DA0();
    void FUN_00998DD0(const wchar_t* source, int count);
};

// FUNCTION: 0x00998DD0
void Owner::FUN_00998DD0(const wchar_t* source, int count) {
    FUN_00998C80((State*)this);
    Obj* p = (Obj*)((char*)this + 0x1c);
    p->FUN_00989F00();
    ((Buffer*)p)->FUN_00985DD0(unk18, source, count);
    ((Buffer*)p)->FUN_0098B960(unk18, unk10, 0, unk20);
    ((Buffer*)p)->FUN_0098BD20(unk18, unk10);
    FUN_00998DA0();
}
