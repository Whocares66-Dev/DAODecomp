struct ScaleformUnknown {
    int vptr;
    unsigned unk04;
    bool FUN_009850D0();
    int FUN_00985120();
};

// FUNCTION: 0x00985120
int ScaleformUnknown::FUN_00985120() {
    unsigned value = unk04;
    if (value > 0 && FUN_009850D0())
        --value;
    return value;
}
