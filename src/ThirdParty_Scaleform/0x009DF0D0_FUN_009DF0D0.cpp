struct Params { int a,b,c,d,e; };
void __cdecl FUN_009DDEF0(Params*, float, void*, void*);
void __cdecl FUN_009DE520(Params*, float, void*, void*);
class ScaleformObject {
    char pad[0x2d8];
    int unk2D8[3];
    int unk2E4[3];
public:
    void FUN_009DF0D0(int a,int b,int c,int d,int e,float f,float g);
};
// Calls two operations with the same five parameters and separate float values.
// FUNCTION: 0x009DF0D0
void ScaleformObject::FUN_009DF0D0(int a,int b,int c,int d,int e,float f,float g) {
    Params p = {a,b,c,d,e};
    FUN_009DDEF0(&p,f,unk2E4,unk2D8);
    p.a=a; p.b=b; p.c=c; p.d=d; p.e=e;
    FUN_009DE520(&p,g,unk2E4,unk2D8);
}
