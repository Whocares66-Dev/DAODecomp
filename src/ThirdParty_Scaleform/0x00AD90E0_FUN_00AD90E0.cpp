struct ScaleformState {
    unsigned char unk0;
    void FUN_00983360();
};
extern ScaleformState DAT_00C3FB84;

// Forwards to the Scaleform state handler when the state byte is above four.
// FUNCTION: 0x00AD90E0
void FUN_00AD90E0() {
    if (DAT_00C3FB84.unk0 >= 5)
        DAT_00C3FB84.FUN_00983360();
}

