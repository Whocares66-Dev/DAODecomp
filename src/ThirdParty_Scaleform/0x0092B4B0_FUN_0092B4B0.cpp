class GFxEditTextCharacter;
class Item;
class Object { public: void FUN_009AE860(); };
class Owner { public: bool FUN_009AEA70(Item*); };
struct Movie {
    char pad0[0x10];
    struct Lookup { virtual void f0(); virtual void f1(); virtual void f2(); virtual Object* f3(int); } lookup;
    char pad14[0x9ca-0x14];
    char unk9CA;
};
class GFxASCharacter {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual Movie* f16();
    void FUN_0097C1C0();
};
class GFxEditTextCharacter : public GFxASCharacter { public: void FUN_0092B4B0(); };
// Updates the associated object and marks the movie dirty before forwarding to the base.
// FUNCTION: 0x0092B4B0
void GFxEditTextCharacter::FUN_0092B4B0() {
    Movie* movie = f16();
    if (movie) {
        Object* obj = movie->lookup.f3(0x1a);
        if (obj) {
            if (((Owner*)obj)->FUN_009AEA70((Item*)this)) obj->FUN_009AE860();
            typedef void (__fastcall *Callback)(Object*, int);
            Callback fn = (*(Callback**)((char*)obj + 8))[1];
            fn(obj, 0);
        }
    }
    movie = f16();
    if (movie) movie->unk9CA = 1;
    FUN_0097C1C0();
}
