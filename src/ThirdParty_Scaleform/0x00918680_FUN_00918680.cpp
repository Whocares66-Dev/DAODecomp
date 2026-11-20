struct ScaleformInner { int pad[4]; int value; };
void FUN_00917ec0(int, int, int);
class GFxMovieDefImpl {
public:
    int pad0[6];
    int field_0x18;
    ScaleformInner* field_0x1C;
    int vfunction2(int param_1);
};
// Forwards the input and two fields to FUN_00917ec0, then returns the input.\n// FUNCTION: 0x00918680
int GFxMovieDefImpl::vfunction2(int param_1) {
    FUN_00917ec0(param_1, field_0x1C->value, field_0x18);
    return param_1;
}

