struct FUN_008DA930Type {
    void* data;
    int size;
    int capacity;
    void FUN_008DA260(int capacity);
    void* Add(int a, int b, int c);
};
// FUNCTION: 0x008DA930
void* FUN_008DA930Type::Add(int a, int b, int c) {
    if (size == capacity) {
        int newCapacity;
        if (capacity != 0)
            newCapacity = capacity * 2;
        else
            newCapacity = 0x10;
        FUN_008DA260(newCapacity);
    }
    int* item = (int*)data + size * 3;
    item[0] = a;
    item[1] = b;
    item[2] = c;
    ++size;
    return (int*)data + size * 3 - 3;
}
