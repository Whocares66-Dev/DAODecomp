struct Interface;
struct FUN_00982E00_type { int Forward(); };
struct FUN_00982E20_type { bool Check(int value); };
struct FUN_00982E40 { int pad0[6]; int unk18; void Run(int, int, int); };
void FUN_0094F110(Interface* p, int value);
extern const char DAT_00B51704[];
extern const char DAT_00B526E4[];

class GASLoadVarsProto {
public:
    static void addRequestHeader(void* param_1);
};

// FUNCTION: 0x009BC8E0
void GASLoadVarsProto::addRequestHeader(void* param_1)
{
    if (!((FUN_00982E20_type*)param_1)->Check(0x1b)) {
        ((FUN_00982E40*)param_1)->Run((int)DAT_00B51704, 0, 0);
        return;
    }
    FUN_00982E00_type* result = (FUN_00982E00_type*)param_1;
    int forwarded = result->Forward();
    if (forwarded) {
        FUN_0094F110((Interface*)(forwarded + 0x14), (int)DAT_00B526E4);
    }
}
