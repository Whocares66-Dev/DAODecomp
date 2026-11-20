int _get_sse2_info();
extern int DAT_00C4DAC4;
// FUNCTION: 0x009049E3
int FUN_009049E3() {
    DAT_00C4DAC4 = _get_sse2_info();
    return 0;
}
