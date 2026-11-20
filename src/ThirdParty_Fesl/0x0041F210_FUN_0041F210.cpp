class FeslObject {
public:
    char pad0[0x38];
    int unk38;
    int unk3C;
    int unk40;
    void FUN_0041F210(int a, int b, int c);
};

// FUNCTION: 0x0041F210
void FeslObject::FUN_0041F210(int a, int b, int c)
{
    unk38 = b;
    unk3C = c;
    unk40 = a;
}
