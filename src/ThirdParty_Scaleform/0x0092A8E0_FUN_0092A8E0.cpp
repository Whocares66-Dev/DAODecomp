struct Inner { void Update(); };
struct S { int pad[0x120 / 4]; Inner inner; char pad2[0x18]; short value; void FUN(float x); };
// FUNCTION: 0x0092A8E0
void S::FUN(float x) {
    value = (short)(x * 20.0f);
    inner.Update();
}
