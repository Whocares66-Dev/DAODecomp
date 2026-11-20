struct Result;
struct Allocator {
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual Result* f3(int);
};
struct Context { char pad0[0x10]; Allocator allocator; };
struct Arg { void* value; unsigned char type; };
struct Result {
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual void f3(void*, Arg*);
    char pad4[4];
    void** unk8;
};
struct Object {
    char pad0[0xc0]; Context* unkC0; char padC4[0x910]; void* unk9D4;
    void FUN_0094E020();
};
// Allocates an object, initializes it with the stored value, and releases it.
// FUNCTION: 0x0094E020
void Object::FUN_0094E020() {
    Arg arg;
    arg.value = unk9D4;
    Allocator* a = &unkC0->allocator;
    arg.type = 8;
    Result* result = a->f3(0x1b);
    if (result) {
        result->f3(unk9D4, &arg);
        ((void (__fastcall *)(Result*, int))result->unk8[1])(result, 0);
    }
}

