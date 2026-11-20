struct GMatrix2D { float m[6]; void SetIdentity(); };
struct Params { int a, b; short c; char d, e, f, g; };
struct Bounds { int a, b; double c, d, e; GMatrix2D matrix; };
class GFxEditTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(Params*);
 char pad[0x80]; int unk84;
 void FUN_0092C6C0(Bounds*, bool);
 void FUN_0092D800();
};
// Initializes character state and default bounds when absent.
// FUNCTION: 0x0092D800
void GFxEditTextCharacter::FUN_0092D800() {
 Params p; p.a=1; p.b=0; p.c=0; p.d=0; p.e=-1; p.f=0; p.g=0;
 v27(&p);
 if (!unk84) {
  Bounds b; b.matrix.SetIdentity(); b.e=0.0; b.d=100.0; b.c=100.0; b.b=0; b.a=0;
  FUN_0092C6C0(&b, true);
 }
}
