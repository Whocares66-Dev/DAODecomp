namespace GraphicsStructures {
class Array {
public:
    Array(unsigned int n);
    ~Array();
    void SetCapacity(unsigned int n);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x00540450
GraphicsStructures::Array::Array(unsigned int n)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (n != 0) {
        SetCapacity(n);
    }
}
