void FUN_00983360();

#pragma pack(push, 1)
class FUN_0091F9D0_type {
public:
    unsigned char tag;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    double value;
    void Set(double input);
};
#pragma pack(pop)

// FUNCTION: 0x0091F9D0
void FUN_0091F9D0_type::Set(double input)
{
    if (tag >= 5) {
        FUN_00983360();
    }
    tag = 3;
    value = input;
}

