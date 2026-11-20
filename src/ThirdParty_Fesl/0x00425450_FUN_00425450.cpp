struct Unknown25450 {
    int pad0[7];
    unsigned flags;
};

// FUNCTION: 0x00425450
unsigned __stdcall FUN_00425450(Unknown25450* value) {
    return value->flags >> 29 & 1;
}
