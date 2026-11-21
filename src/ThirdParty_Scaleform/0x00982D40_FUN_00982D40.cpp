struct RefObj { int pad[3]; int refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (!refs) FUN_009802B0(); } };
struct Key { RefObj* p; };
struct Obj;
struct GASValue { int data[3]; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00980BA0(Obj*, unsigned char); void FUN_00980BF0(); };
struct ContextData { int pad[4]; RefObj* object; Obj* FUN_00939590(const Key&); };
struct Context { int pad[30]; ContextData* data; };
struct Input { char type; char pad[3]; RefObj* object; };
// Retrieves a value associated with the referenced object in a context.
// FUNCTION: 0x00982D40
GASValue* __fastcall FUN_00982D40(Input* self, void*, GASValue* out, Context* context) {
 if (context && self->type == 11) {
  Key key; key.p = context->data->object; ++key.p->refs;
  RefObj* p = self->object; ++p->refs;
  key.p->Release();
  key.p = p;
  ContextData* data = context->data;
  Obj* obj = data->FUN_00939590(key);
  GASValue local;
  local.FUN_00980BA0(obj, 0);
  out->FUN_00980E00(&local, 0);
  local.FUN_00980BF0();
  key.p->Release();
 } else out->FUN_00980BA0(0, 0);
 return out;
}


