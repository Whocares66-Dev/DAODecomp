void* __stdcall Alloc(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, size_t count);
class FUN_00917380_owner {
public:
    char pad[0x68];
    void* data;
    unsigned int size;
    void FUN_00917380(const void* src, unsigned int size);
};
// FUNCTION: 0x00917380
void FUN_00917380_owner::FUN_00917380(const void* src, unsigned int size) {
    void* dst = Alloc(size);
    data = dst;
    if (dst) {
        this->size = size;
        memcpy(dst, src, size);
    }
}
