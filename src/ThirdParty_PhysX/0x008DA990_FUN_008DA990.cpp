namespace GraphicsStructures {
class Array {
public:
    Array(unsigned int capacity);
    ~Array();
    void SetCapacity(unsigned int n);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x008DA990
GraphicsStructures::Array::Array(unsigned int capacity)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (capacity != 0) {
        SetCapacity(capacity);
    }
}
