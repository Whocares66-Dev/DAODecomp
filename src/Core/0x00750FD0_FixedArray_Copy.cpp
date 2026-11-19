void* __cdecl operator_new(unsigned int size);
void* __cdecl memset(void* dst, int value, unsigned int count);

struct FixedArray {
    FixedArray(const FixedArray& source);
    void Copy(void* source, unsigned int count);
    unsigned int* _Data;
    unsigned int _Count;
};

// FUNCTION: 0x00750FD0
void FixedArray::Copy(void* source, unsigned int count)
{
    _Count = count;
    if (count <= 0) return;
    _Data = new unsigned int[count]();
    unsigned int i = 0;
    if (_Count > 0) {
        do {
            _Data[i] = (*(unsigned int**)source)[i];
            ++i;
        } while (i < _Count);
    }
}
