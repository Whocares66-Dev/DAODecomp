struct Event { int a; int b; short c; char d, e, f, g; };
struct Flag { char value; __forceinline bool Test() { return value != 1; } };
struct Data { char pad[0xab4]; char unkAB4; char pad2[0x31]; Flag unkAE6; };
class GFxSprite {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual Data* v16();
 virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
 virtual void OnButtonEvent(Event*);
 bool FUN_00967F80();
 bool FUN_00968210(int, int);
};
// Dispatches a button event when the sprite is eligible.
// FUNCTION: 0x00968210
bool GFxSprite::FUN_00968210(int, int) {
 if (FUN_00967F80() && v16()->unkAB4 && v16()->unkAE6.Test()) {
  Event e; e.a=0x4000; e.b=0; e.c=0; e.d=0; e.e=-1; e.f=0; e.g=0;
  OnButtonEvent(&e);
 }
 return true;
}

