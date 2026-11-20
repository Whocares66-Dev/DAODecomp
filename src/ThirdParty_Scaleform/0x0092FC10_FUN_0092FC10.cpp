class FUN_0092FC10_Class {
public:
    unsigned char type;
    unsigned char pad[3];
    int value;
    int FUN_00983C00(int* value);
    void FUN_00983360();
    void FUN_0092FC10(int* param_1, FUN_0092FC10_Class* param_2);
};

// FUNCTION: 0x0092FC10
void FUN_0092FC10_Class::FUN_0092FC10(int* param_1, FUN_0092FC10_Class* param_2)
{
    int shift = param_2->FUN_00983C00(param_1);
    int result = FUN_00983C00(param_1);
    result <<= shift;
    if (type >= 5)
        FUN_00983360();
    value = result;
    type = 4;
}
