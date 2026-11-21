struct Value { int x; Value() {} Value(int v):x(v){} Value(const Value& v):x(v.x){} };
struct Outer { void FUN_00965110(int, Value); };
struct GRenderer { struct Cxform { int a[8]; Cxform() throw(); }; };
struct GMatrix2D { int a[6]; void SetIdentity() throw(); };
struct Ref { char pad[8]; void (**vt)(); };
struct Data { GRenderer::Cxform cx; GMatrix2D matrix; int a; float b; int c; Value value; short d; char e,f; Ref* ref; Data() throw() { matrix.SetIdentity(); b=0.0; value.x=0x40000; ref=0; e=0; f=0; c=0; d=0; a=0; } };
struct GFxSprite;
struct Command { int unk0,unk4; char pad8[0x3c]; int unk44; int unk48; int unk4C; Value unk50; short unk54; char unk56,unk57; int unk58,unk5C; void FUN_0094D950(int*,GFxSprite*,int); void FUN_0094ECC0(GFxSprite*, int); };
struct GFxSprite : Outer { Command* FUN_00967120(Data*,int*,int,Value,int); };
// Executes a placement command using the sprite and placement flags.
// FUNCTION: 0x0094ECC0
void Command::FUN_0094ECC0(GFxSprite* sprite,int arg) {
 switch(unk5C) {
 case 0: { Value* v; if(unk4 == 4) v=&unk50; else { arg=0x40000; v=(Value*)&arg; } sprite->FUN_00965110(unk4C, *v); break; }
 case 1: { Data data; int n=arg; int flags=1; if(unk57) flags|=4; if(unk56) flags|=2; if(unk44) flags|=8; if(unk58) flags|=16; if(sprite->FUN_00967120(&data,&n,unk4C,Value(0x40000),flags)) FUN_0094D950((int*)&data,sprite,-1); if(data.ref) { typedef void (__fastcall *Fn)(Ref*,int); ((Fn)data.ref->vt[1])(data.ref,0); } break; }
 case 2: { Data data; int n=arg; int flags=0; if(unk57) flags|=4; if(unk56) flags|=2; if(unk44) flags|=8; if(unk58) flags|=16; Command* p=sprite->FUN_00967120(&data,&n,unk4C,Value(0x40000),flags); if(p) p->FUN_0094D950((int*)&data,sprite,n); if(data.ref) { typedef void (__fastcall *Fn)(Ref*,int); ((Fn)data.ref->vt[1])(data.ref,0); } break; }
 }
}


