struct FUN_009A0300_Owner {
    int pad0[4];
    unsigned* values;
    void Set(unsigned index, unsigned value);
};

// Stores a value in the indexed array at +0x10 when the index is in range.
// FUNCTION: 0x009A0300
void FUN_009A0300_Owner::Set(unsigned index, unsigned value) {
    unsigned* values = this->values;
    if (values && index < values[0])
        values[index + 1] = value;
}
