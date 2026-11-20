struct ObjectLayout;
struct Block { char pad[0x74]; ObjectLayout* unk74; };
struct Value { char type; char pad[3]; char data; };
struct Interface { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Entry { int FUN_00983C00(Block*); };
struct State { int pad; Value* value; Interface* iface; char padC[12]; Block* block; int count; Entry* FUN_00983430(unsigned); };
void __fastcall FUN_00983360(Value*);
char* __fastcall FUN_00983430(State*, void*, unsigned);
int __fastcall FUN_00983C00(char*, void*, Block*);
int __fastcall FUN_00965D30(ObjectLayout*);
// Sets a result flag based on a comparison with the associated object.
// FUNCTION: 0x009307F0
void FUN_009307F0(State* s) {
 if (s->count >= 1) {
  Value* v = s->value;
  FUN_00983360(v); v->type = 2; v->data = 0;
  ObjectLayout* obj;
  Interface* iface = s->iface;
  if (!iface) obj = s->block->unk74;
  else {
   if (iface->f2() != 2) return;
   if (!s->iface) return;
   obj = (ObjectLayout*)((char*)s->iface - 0x6c);
  }
  if (obj) {
   int n = s->FUN_00983430(0)->FUN_00983C00(s->block);
   if (n < FUN_00965D30(obj)) {
    v = s->value; FUN_00983360(v); v->type = 2; v->data = 1;
   }
  }
 }
}

