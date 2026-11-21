// The receiver class is unidentified; its layout is a stand-in, not a proposed name.
struct GMatrix2D { float m[8]; void SetIdentity(); };
struct Value { int v; Value() {} };
struct Item { Value v; GMatrix2D matrix; Item() { matrix.SetIdentity(); } };
struct Renderer {
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(int, unsigned, int, void*); virtual void v40(); virtual void v44(int,int,int,int,unsigned); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(int,Item*,Item*,Item*);
};
struct ContextData { int pad[5]; Renderer* renderer; };
struct Context { ContextData* data; };
struct State { char active; int value; char pad[32]; bool FUN_009D0350(Item*,Context*,float,int); void FUN_009D06B0(Context*,float,int); };
struct FUN_009D09B0_Object { unsigned count; int indices[3]; int unk10,unk14; unsigned unk18; int unk1c; int unk20; void FUN_009D09B0(Context*,State*,int,int,int,float,int,bool); };
// Sets renderer state and draws indexed primitives.
// FUNCTION: 0x009D09B0
void FUN_009D09B0_Object::FUN_009D09B0(Context* context, State* states, int enabled, int a, int b, float f, int extra, bool multi) {
 Renderer* r = context->data->renderer; int zero = 0;
 if (unk18 > 0) {
  if (multi) {
   Item items[3]; Item* values[3] = {0,0,0};
   if (enabled && count > 0) {
    unsigned i=0; do {
     int n=extra ? extra+indices[i]*24 : 0; int idx=indices[i];
     if (idx != -1 && states[idx].FUN_009D0350(&items[i],context,f,n)) values[i]=&items[i];
    } while (++i<count);
   }
   r->v60(unk10,values[0],values[1],values[2]);
  } else if (enabled) {
   int n=extra ? extra+indices[0]*24 : 0;
   states[indices[0]].FUN_009D06B0(context,f,n);
  }
  struct { int* p; char flag; } local = {&unk20,0};
  r->v3c(unk14,unk18,1,&local);
  r->v44(a,0,b,0,unk18/3);
 }
}




