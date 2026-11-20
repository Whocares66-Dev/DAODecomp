class GASNumberObject {
public:
    char pad0[0x30];
    double value;
    float FUN_00983A20(int value);
    void vfunction2(int a, GASNumberObject* b);
};

// FUNCTION: 0x009B2C60
void GASNumberObject::vfunction2(int a, GASNumberObject* b)
{
    value = b->FUN_00983A20(a);
}
