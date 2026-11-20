// Candidate for 0x009A7450 GASRectangleProto::setEmpty. Check: python tools/daocheck.py <this file>

// Checks the object's type tag (0x11): the callee's this is the object (ecx), one stack argument.
struct FUN_00982E20 {
    bool Run(int value);
};
// Error reporter of the FUN_00982E40 class (Run: format string, then two ints).
struct FUN_00982E40 {
    int pad0[6];
    int unk18;
    void Run(const char* name, int arg2, int arg3);
};
// Stores the rectangle's four doubles through out (the ordinal value comes from +0x18).
struct FUN_009A60A0 {
    void Run(int value, double* out);
};

class GASRectangleProto {
public:
    static void setEmpty(void* param_1);
};

// FUNCTION: 0x009A7450
void GASRectangleProto::setEmpty(void* param_1) {
    if (!((FUN_00982E20*)param_1)->Run(0x11)) {
        ((FUN_00982E40*)param_1)->Run("Rectangle", 0, 0);
        return;
    }
    int v = *(int*)((char*)param_1 + 8);
    void* self = v ? (void*)(v - 0x10) : 0;
    double arr[4];
    arr[0] = 0.0;
    arr[1] = 0.0;
    arr[2] = 0.0;
    arr[3] = 0.0;
    ((FUN_009A60A0*)self)->Run(*(int*)((char*)param_1 + 0x18), arr);
}
