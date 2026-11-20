struct FUN_00986B60_Layout {
    int pad0[5];
    int* data;
    int count;
    int GetLast() const;
};

// Returns the last 32-bit element when count is positive, otherwise zero.
// FUNCTION: 0x00986B60
int FUN_00986B60_Layout::GetLast() const {
    int index = count - 1;
    if (index >= 0 && index < count) {
        return data[index];
    }
    return 0;
}
