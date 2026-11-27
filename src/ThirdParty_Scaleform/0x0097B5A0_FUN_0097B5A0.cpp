struct Value {
  int x;
  Value(const Value &v) : x(v.x) {}
};
struct Outer {
  char pad0[0x14];
  Value value;
  int unk18;
  char pad1C[8];
  void *unk24;
  char pad28[0x7c];
  void FUN_00965110(int a, Value b);
  void FUN_0097B5A0();
  __forceinline int GetDepth() const { return unk18; }
};
struct Inner {
  virtual void v0();
  virtual void v1();
  virtual int GetType();
  Outer *ToOuter();
};
// Forwards the stored value pair to its enclosing Outer when the embedded
// object resolves.
// FUNCTION: 0x0097B5A0
void Outer::FUN_0097B5A0() {
  if (unk24) {
    Outer *target = ((Inner *)((char *)unk24 + 0x6c))->ToOuter();
    if (target)
      target->FUN_00965110(GetDepth(), value);
  }
}
