struct FUN_0092A860
{
    int pad0[0x4c];
    unsigned char pad130[3];
    unsigned char unk133;
    void Update(unsigned value);
};

// Update the high bit at object offset 0x133 based on the argument.
// FUNCTION: 0x0092A860
void FUN_0092A860::Update(unsigned value)
{
    if (value > 1)
        unk133 |= 0x80;
    else
        unk133 &= 0x7f;
}
