class FUN_00998E30;
struct RefVTable { void (__thiscall *add)(FUN_00998E30*); void (__fastcall *release)(FUN_00998E30*, int); };
class FUN_00998E30 { public: int pad[2]; RefVTable* vtable; void Set(int); };
struct Context { char pad[0x1c]; FUN_00998E30* object; };
struct Data { char pad[0x11c]; Context* context; };
struct Result { char pad[0x9ca]; char flag; };
class GFxEditTextCharacter { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual Result* v16();
 char pad[0x98]; Data* data;
 void FUN_009221A0(int value);
};
// Updates the associated object and marks the returned character dirty.
// FUNCTION: 0x009221A0
void GFxEditTextCharacter::FUN_009221A0(int value) {
 Context* c = data->context;
 if (c) {
  FUN_00998E30* p = c->object;
  if (p) {
   p->vtable->add(p);
   p->Set(value);
   Result* r = v16();
   if (r) r->flag = 1;
   p->vtable->release(p, 0);
  }
 }
}
