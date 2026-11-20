struct Source { void* FUN_0097DC20(); };
struct Target {
    void FUN_00983E70(void*);
    void FUN_00983EA0(Source*);
};

// Forwards a source result to the target, or clears it for a null source.
// FUNCTION: 0x00983EA0
void Target::FUN_00983EA0(Source* source) {
    FUN_00983E70(source ? source->FUN_0097DC20() : 0);
}
