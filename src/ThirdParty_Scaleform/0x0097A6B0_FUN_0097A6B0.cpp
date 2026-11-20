struct VecLike {
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
    VecLike& FUN_00979600(const VecLike& other);
};
struct Owner {
    VecLike* data;
    int count;
    void FUN_009796E0(int size);
    void FUN_0097A6B0(const VecLike& value);
};
// Copies a value into the next slot after growing the backing array.
// FUNCTION: 0x0097A6B0
void Owner::FUN_0097A6B0(const VecLike& value)
{
    int index = count + 1;
    FUN_009796E0(index);
    data[index - 1].FUN_00979600(value);
}

