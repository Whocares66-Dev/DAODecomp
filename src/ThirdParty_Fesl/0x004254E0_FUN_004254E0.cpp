extern int DAT_00BF1494;
struct FeslForwardTarget {
    void FUN_00424580(int context, int value);
};

// Forwards two arguments and a global context pointer to FUN_00424580.
// FUNCTION: 0x004254E0
void __stdcall FUN_004254E0(FeslForwardTarget* self, int value)
{
    self->FUN_00424580(DAT_00BF1494, value);
}
