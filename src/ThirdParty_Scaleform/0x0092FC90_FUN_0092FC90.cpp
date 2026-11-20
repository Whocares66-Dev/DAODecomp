// best attempt, score 0 (0 = match), flash, from a run that did not finish (no-result: rate limited: agy usage limit: AGY_ERROR: {"short_error":"RESOURCE_EXHAUSTED (code 429): Individual quota reached. Pleas)
struct ScaleformState {
    unsigned char state;
    unsigned value;
    int FUN_00983CF0(unsigned*);
    void FUN_00983360();
    void FUN_0092FC90(unsigned*, void*);
};

struct ScaleformOperand {
    int FUN_00983C00(unsigned*);
};

// Forwards state updates through Scaleform helpers and stores a shifted value.
// FUNCTION: 0x0092FC90
void ScaleformState::FUN_0092FC90(unsigned* value, void* operand) {
    unsigned shift = ((ScaleformOperand*)operand)->FUN_00983C00(value);
    unsigned result = FUN_00983CF0(value);
    unsigned shifted = result >> shift;
    if (state >= 5)
        FUN_00983360();
    this->value = shifted;
    state = 4;
}
