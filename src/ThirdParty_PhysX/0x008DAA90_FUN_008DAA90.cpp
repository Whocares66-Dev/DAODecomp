struct PtrArray {
    void** items;
    int size;
    int capacity;
    void FUN_008DA180(int n);
    void** FUN_008DAA90(void* value);
};

// FUNCTION: 0x008DAA90
void** PtrArray::FUN_008DAA90(void* value)
{
    if (size == capacity) {
        int n;
        if (capacity != 0)
            n = capacity * 2;
        else
            n = 0x10;
        FUN_008DA180(n);
    }
    items[size] = value;
    ++size;
    return items + size - 1;
}
