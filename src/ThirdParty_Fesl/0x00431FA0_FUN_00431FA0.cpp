typedef void (__thiscall *FeslCallback)(void*, int, int);
struct FeslCallbackData {
    int unk0;
    char* unk4;
    FeslCallback unk8;
    int unkC;
};
// Invokes the callback with its context pointer adjusted by the stored offset.
// FUNCTION: 0x00431FA0
void FUN_00431FA0(FeslCallbackData* volatile input, volatile int arg1, volatile int arg2)
{
    FeslCallbackData* data = input;
    int b = arg2;
    int a = arg1;
    data->unk8(data->unk4 + data->unkC, a, b);
}
