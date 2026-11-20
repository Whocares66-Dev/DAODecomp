struct Buffer
{
    unsigned short* data;
    unsigned size;
    unsigned capacity;
    unsigned short* FUN_00984FE0(unsigned unused, unsigned index, unsigned count);
};
class GMemory { public: static void* __stdcall Realloc(void* ptr, unsigned newSize); };
void* __cdecl memmove(void* dst, const void* src, size_t count);

// FUNCTION: 0x00984FE0
unsigned short* Buffer::FUN_00984FE0(unsigned unused, unsigned index, unsigned count)
{
    unsigned oldSize = size;
    unsigned needed = oldSize + count;
    if (capacity < needed)
    {
        void* oldData = data;
        unsigned bytes = needed * 2;
        data = (unsigned short*)GMemory::Realloc(oldData, bytes);
        oldSize = size;
        capacity = oldSize + count;
    }
    if (oldSize - index != 0)
        memmove(data + index + count, data + index, (oldSize - index) * 2);
    size += count;
    return data + index;
}
