// Candidate for 0x009B3C00 FUN_009B3C00. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

void __fastcall FUN_009B3B40(void* object);

#pragma pack(push, 1)
class ScaleformObject
{
public:
    int pad0[4];
    int pad10[0x193];
    int unk65c[7];
    unsigned char unk678;
    unsigned short unk679;
    unsigned char unk67b;

    void FUN_009B3C00();
};
#pragma pack(pop)

// FUNCTION: 0x009B3C00
void ScaleformObject::FUN_009B3C00()
{
    FUN_009B3B40((char*)this + 0x10);
    unk65c[0] = 0;
    unk65c[1] = 0;
    unk65c[2] = 0;
    unk65c[3] = 0;
    unk65c[4] = 0;
    unk65c[5] = 0;
    unk65c[6] = 0;
    unk678 = 0;
    unk679 = 0;
    unk67b = 0;
}
