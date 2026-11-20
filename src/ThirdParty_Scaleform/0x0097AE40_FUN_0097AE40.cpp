// Hashes the image file key string and combines its other key fields.
struct HashInput { unsigned* data; unsigned size; };
class GFxImageFileKeyInterface {
public:
    int vfunction5(int param_1);
};
int __stdcall FUN_0090F0D0(const unsigned* data, unsigned value, unsigned seed);

__forceinline HashInput ReadHashInput(unsigned* p) { HashInput r; r.size = *p & 0x7fffffff; r.data = p + 3; return r; }
// FUNCTION: 0x0097AE40
int GFxImageFileKeyInterface::vfunction5(int param_1)
{
    unsigned* image = *(unsigned**)(param_1 + 0x18);
    unsigned* key = *(unsigned**)((char*)image + 0x18);
    HashInput input = ReadHashInput(key);
    unsigned hash = FUN_0090F0D0(input.data, input.size, 0x1505);
    unsigned value = *(unsigned*)(param_1 + 0x14) ^ *(unsigned*)(param_1 + 0x10);
    return (value >> 7) ^ *(unsigned*)((char*)image + 0x10) ^ value ^ hash;
}


