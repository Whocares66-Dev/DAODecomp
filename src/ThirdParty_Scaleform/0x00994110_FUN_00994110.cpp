struct GMemory { static void* __stdcall Alloc(unsigned int); };
unsigned* __fastcall FUN_009DC6D0(unsigned*);
struct GFxDrawingContext { GFxDrawingContext(); };
struct FUN_009DBEF0_t;
struct Holder { int pad[7]; FUN_009DBEF0_t* object; };
int __fastcall FUN_00991530(Holder*);
struct FUN_009DBEF0_t {
    int pad[43]; float a, b; short c; short pad2;
    void* operator new(unsigned int n) { return GMemory::Alloc(n); }
    FUN_009DBEF0_t() throw() {
        FUN_009DC6D0((unsigned*)this);
        ((GFxDrawingContext*)((char*)this + 0x1c))->GFxDrawingContext::GFxDrawingContext();
        a = -1.0f; c = 0; b = -1.0f;
    }
};
// Initializes the drawing object if absent, then finds or adds an entry.
// FUNCTION: 0x00994110
void __fastcall FUN_00994110(Holder* self) {
    if (!self->object) self->object = new FUN_009DBEF0_t;
    FUN_00991530(self);
}


