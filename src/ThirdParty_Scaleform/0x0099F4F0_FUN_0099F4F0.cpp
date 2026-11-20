struct Temp { unsigned unk0; unsigned FUN_0099E000(unsigned value); };
struct Owner {
    void FUN_0099F3F0(unsigned* param, unsigned value);
    void FUN_0099F4F0(unsigned* param);
};
// FUNCTION: 0x0099F4F0
void Owner::FUN_0099F4F0(unsigned* param) {
    Temp temp;
    unsigned value = temp.FUN_0099E000(*param);
    FUN_0099F3F0(param, value);
}
