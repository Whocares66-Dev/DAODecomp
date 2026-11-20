struct Value {
 unsigned char type; int pad[3];
 bool FUN_00982F20(void*);
 void FUN_00983360();
};
struct Context { char pad[0x78]; void* unk78; };
struct Interface {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
 virtual bool f34(void*, void*, Value*);
};
struct ScaleformThing {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54(); virtual Context* f58();
 char pad04[0x68]; Interface unk6C;
 bool FUN_00967F80(); int FUN_00968290();
};
// Tests a value obtained from the sprite's interface against its context.
// FUNCTION: 0x00968290
int ScaleformThing::FUN_00968290() {
 if (FUN_00967F80()) {
 Context* context = f58();
 Value value; value.type = 0;
 void** slot = &context->unk78;
 void* field = *slot;
 if (unk6C.f34(slot, (char*)field + 0x1d4, &value) && !value.FUN_00982F20(context)) {
  if (value.type >= 5) value.FUN_00983360();
  return 0;
 }
 if (value.type >= 5) value.FUN_00983360();
 return 1;
 }
 return 0;
}


