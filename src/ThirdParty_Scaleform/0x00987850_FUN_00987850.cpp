struct CursorState {
    int pad[5];
    struct Entries { unsigned* data; int count; } *entries;
    int index;
    struct Fallback { int first; int count; } *fallback;
    unsigned cursor;
    struct Value { int first; int value; }* FUN_00987770();
    void FUN_00987800();
    void FUN_00987850(int param_1);
};
// Repeatedly advances the cursor while the current value is below the requested value.`r`n// FUNCTION: 0x00987850
void CursorState::FUN_00987850(int param_1)
{
    while (cursor < (unsigned)fallback->count) {
        Value* value = FUN_00987770();
        if (value->value < param_1)
            FUN_00987800();
        else
            return;
    }
}
