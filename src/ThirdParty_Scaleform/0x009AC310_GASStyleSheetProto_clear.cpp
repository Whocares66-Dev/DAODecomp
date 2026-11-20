#include <new>
class GASStyleSheetProto { public: static void clear(void* self); };
class FUN_00982E20 { public: bool Check(int value); };
class FUN_00982E40 { public: int pad0[6]; int unk18; void Run(const char*, int, int); };
class GFxTextParagraphFormat { public: GFxTextParagraphFormat() throw(); };
extern const char DAT_00B50920[];
struct BaseA { int a[4]; };
struct BaseB { int b[4]; };
struct Derived : BaseA, BaseB { int c[8]; };
// FUNCTION: 0x009AC310
void GASStyleSheetProto::clear(void* self)
{
    if (!((FUN_00982E20*)self)->Check(0x1f)) {
        ((FUN_00982E40*)self)->Run(DAT_00B50920, 0, 0);
    } else {
        BaseB* value = *(BaseB**)((char*)self + 8);
        if (value) {
            Derived* d = static_cast<Derived*>(value);
            if (d) {
                void* destination = (char*)d + 0x30;
                __assume(destination != 0);
                new (destination) GFxTextParagraphFormat;
            }
        }
    }
}
