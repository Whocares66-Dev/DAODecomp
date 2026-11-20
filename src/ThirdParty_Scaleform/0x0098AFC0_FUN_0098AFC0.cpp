struct ScaleformUnknown {
    int unk0;
    unsigned length;
    void FUN_0098AF80(unsigned, unsigned);
    void FUN_0098AFC0(unsigned position);
};

// FUNCTION: 0x0098AFC0
void ScaleformUnknown::FUN_0098AFC0(unsigned position) {
    unsigned length = this->length;
    position = position < length ? position : length;
    FUN_0098AF80(length - position, length);
}
