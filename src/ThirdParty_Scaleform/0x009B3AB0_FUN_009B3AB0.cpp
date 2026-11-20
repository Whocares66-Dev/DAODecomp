struct State {
    unsigned int values[8];
    unsigned int state;
    unsigned int index;
};

// Advances the ring index and updates its selected value.
// FUNCTION: 0x009B3AB0
unsigned int __fastcall FUN_009B3AB0(State* self) {
    self->index = (self->index + 1) & 7;
    unsigned long long value = (unsigned long long)self->values[self->index] * 0x2ab5245eULL + self->state;
    unsigned int sum = (unsigned int)(value >> 32) + (unsigned int)value;
    unsigned int high = (unsigned int)(value >> 32);
    self->state = high;
    if (sum < high) {
        ++sum;
        ++self->state;
    }
    unsigned int result = -2 - sum;
    self->values[self->index] = result;
    return result;
}


