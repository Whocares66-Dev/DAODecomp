struct FUN_009804B0Receiver { int FUN_009804B0(const char*); };
struct ScaleformObject { void* FUN_00955B90(void*); };
struct Node { char pad[12]; int refs; void FUN_009802B0(); };
struct Context { char pad[0x23c]; FUN_009804B0Receiver receiver; };
struct Result { char pad[0x78]; Context* context; };
struct Provider { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual Result* f5c(); };
struct FUN_009560D0Receiver { char pad[0x24]; Provider* provider; char pad28[0x9c4]; ScaleformObject* object; void* FUN_009560D0(const char*); };
// Looks up a string key in the associated Scaleform object.
// FUNCTION: 0x009560D0
void* FUN_009560D0Receiver::FUN_009560D0(const char* text) {
 if (object && provider) {
  Result* r = ((Provider* volatile&)provider)->f5c();
  Context* c = r->context;
  Node* node = (Node*)c->receiver.FUN_009804B0(text);
  ++node->refs;
  text = (const char*)node;
  void* result = object->FUN_00955B90(&text);
  if (--node->refs == 0) node->FUN_009802B0();
  return result;
 }
 return 0;
}

