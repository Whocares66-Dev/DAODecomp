struct Value { int a, b; };
struct Item { int a,b,c; };
struct Target {
 virtual void v0(); virtual void v1(); virtual void v2(Value*); virtual void v3(Value*);
};
struct Target2 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(Value*);
};
struct Object {
 int pad0[10]; Target* unk28; int pad2c[174]; int unk2E4; Target2* unk2E8; Item unk2EC[3];
 Value* FUN_0091E860(Value*, Item*);
 void FUN_0091E8E0();
};
// Applies converted values to the target objects.
// FUNCTION: 0x0091E8E0
void Object::FUN_0091E8E0() {
 Value value;
 if (unk2E4 == 1) {
  unk2E8->v13(FUN_0091E860(&value, &unk2EC[1]));
 } else {
  Target* target = unk28;
  typedef void (__thiscall *Method)(Target*, Value*);
  Method* slot = *reinterpret_cast<Method**>(target) + 2;
  (*slot)(target, FUN_0091E860(&value, &unk2EC[unk2E4]));
  target = unk28;
  slot = *reinterpret_cast<Method**>(target) + 3;
  (*slot)(target, FUN_0091E860(&value, &unk2EC[2]));
 }
}

