struct Param;
unsigned FUN_00920150(void*, Param*, Param**);
struct Inner { void FUN_009261F0(unsigned, Param*); };
struct Obj {
    int pad[5];
    Inner inner;
    void FUN_00926AF0(Param* p);
};
// Inserts the result of a lookup alongside the original parameter.
// FUNCTION: 0x00926AF0
void Obj::FUN_00926AF0(Param* p) {
    inner.FUN_009261F0(FUN_00920150(&inner, p, &p), p);
}
