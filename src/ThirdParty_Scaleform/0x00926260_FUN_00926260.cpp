struct Entry {
    int fields[4];
    void FUN_00983480(const void*);
};

struct ScaleformArray {
    Entry* data;
    unsigned size;
    void FUN_00924320(unsigned);
    void Append(const void*);
};

// Appends one entry and copies its 16-byte payload into the array.
// FUNCTION: 0x00926260
void ScaleformArray::Append(const void* value)
{
    unsigned count = size + 1;
    FUN_00924320(count);
    data[count - 1].FUN_00983480(value);
}
