
struct GFxMovieRoot {
    int pad[14];
    struct Block { int words[13]; } data;

    void vfunction22(void* destination);
};

struct RefData {
    void FUN_0090F6E0(const char*);
};
void __fastcall FUN_0090FC30(RefData*);
bool __cdecl FUN_0090C600(RefData*);


// Updates the output from the wrapped object's virtual method and validates it.

// From src/ThirdParty_Scaleform/0x0094D620_FUN_0094D620.cpp
// FUNCTION: 0x0094D620 GFxMovieRoot::vfunction22
void GFxMovieRoot::vfunction22(void* destination)
{
    *static_cast<Block*>(destination) = data;
}

// From src/ThirdParty_Scaleform/0x0094E4C0_FUN_0094E4C0.cpp
// FUNCTION: 0x0094E4C0
bool __fastcall FUN_0094E4C0(int* self, void*, RefData* output)
{
    if (!self[9]) {
        FUN_0090FC30(output);
        return false;
    }
    struct {
        virtual void f0() {} virtual void f1() {} virtual void f2() {} virtual void f3() {}
        virtual void f4() {} virtual void f5() {} virtual void f6() {} virtual void f7() {}
        virtual void f8() {} virtual void f9() {} virtual void f10() {} virtual const char* f11() { return 0; }
    } *object;
    *(int*)&object = self[10];
    const char* value = object->f11();
    output->FUN_0090F6E0(value);
    if (!FUN_0090C600(output)) {
        FUN_0090FC30(output);
        return false;
    }
    return true;
}
