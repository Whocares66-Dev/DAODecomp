struct ScaleformObject {
    unsigned char state;
    unsigned char pad[3];
    int valueWords[2];
    double FUN_00983A20(int* param);
    void FUN_00983360();
    void FUN_00983DF0(int* param);
};

// Stores the computed value and advances the object's state.
// FUNCTION: 0x00983DF0
void ScaleformObject::FUN_00983DF0(int* param)
{
    double value = FUN_00983A20(param);
    if (state >= 5)
        FUN_00983360();
    state = 3;
    *(double*)((char*)this + 4) = value;
}
