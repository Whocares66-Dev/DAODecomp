struct Src943A50 { char data[1]; };
struct Obj943A50 {
 int a; short b; char c,d,e,f,g,h;
 int i; short j; char k,l,m,n,o,p;
 int q; short r,s;
 __forceinline Obj943A50() : a(0), b(0), c(0), d(0), e(0), f(0), g(0), h(0), i(0), j(0), k(0), l(0), m(0), n(0), o(0), p(0), q(0), r(0), s(0) {}
 void Copy(const Src943A50&);
};
class FUN_00998420_Object;
class FUN_00997660_Object { public: void FUN_00997660(FUN_00998420_Object*, int*, float*, void*); };
class FUN_009B0780_Object { public: void FUN_009B0780(int*, float*, void*, int, Obj943A50*, FUN_00997660_Object*); };
class FUN_00998420_Object {
public:
 char pad0[0x1c]; FUN_00997660_Object* unk1C; char pad20[0xc]; FUN_009B0780_Object unk2C; char pad2D[0x120-0x2d]; Src943A50 unk120; char pad121[0x14d-0x121]; unsigned char unk14D, unk14E;
 void FUN_00995980();
 void FUN_00998420(int*, float*, void*, int);
};
// Copies render state and forwards the supplied arguments to the contained object.
// FUNCTION: 0x00998420
void FUN_00998420_Object::FUN_00998420(int* a, float* b, void* c, int d) {
 if (unk14E & 3) FUN_00995980();
 Obj943A50 x;
 x.Copy(unk120);
 if (unk14D & 0x40) { x.d |= 1; x.l |= 1; }
 if (unk14D & 0x80) { x.d |= 2; x.l |= 2; }
 if (unk1C) { unk1C->FUN_00997660(this,a,b,c); unk2C.FUN_009B0780(a,b,c,d,&x,unk1C); }
 else unk2C.FUN_009B0780(a,b,c,d,&x,0);
}

