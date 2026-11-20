namespace GraphicsStructures {
class Array {
public:
    void SetCapacity(unsigned int n);
    int* Add(int a, int b, int c, int d);
private:
    int* unk0;
    int unk4;
    int unk8;
};
}
// FUNCTION: 0x008DA9C0
int* GraphicsStructures::Array::Add(int a, int b, int c, int d)
{
    int capacity = unk8;
    if (unk4 == capacity) {
        if (capacity != 0)
            capacity *= 2;
        else
            capacity = 0x10;
        SetCapacity(capacity);
    }
    int* item = unk0 + unk4 * 4;
    item[0] = a; item[1] = b; item[2] = c; item[3] = d;
    ++unk4;
    return unk0 + unk4 * 4 - 4;
}
