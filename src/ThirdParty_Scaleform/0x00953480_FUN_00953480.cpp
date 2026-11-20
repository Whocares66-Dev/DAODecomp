struct Object;
struct Allocator { void (__fastcall *unk0)(); void (__fastcall *unk4)(Object*, int); };
struct Object { int unk0, unk4; Allocator* unk8; };
struct Data { Object* unk0; int unk4[5]; short unk18; char unk1a; char unk1b; };
struct ScaleformContext {
 __declspec(noalias) void FUN_00952940(int, int, unsigned char*, Data*);
 __declspec(noalias) void FUN_009533A0(Data*);
 void FUN_00953480();
};
// Initializes data, passes it to a helper, then releases its object.
// FUNCTION: 0x00953480
void ScaleformContext::FUN_00953480() {
    Data data;
    unsigned char flag;
    data.unk0 = 0;
    data.unk18 = 0;
    data.unk1b = 0;
    flag = 0x80;
    FUN_00952940(9, 5, &flag, &data);
    FUN_009533A0(&data);
    if (data.unk0) return data.unk0->unk8->unk4(data.unk0, 0);
}
