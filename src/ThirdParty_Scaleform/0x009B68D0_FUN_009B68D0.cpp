class Value {
public:
    unsigned char type;
    void FUN_00983360();
};

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

template<class T>
struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned packedCapacity;

    __forceinline void Resize(unsigned newSize);
    void FUN_00985E80(unsigned newCapacity);
};

template<class T>
__forceinline void GArrayDataBase<T>::Resize(unsigned newSize)
{
    const unsigned capacityMask = 0x3fffffff;
    unsigned packed = packedCapacity;
    unsigned capacity = packed & capacityMask;
    size = newSize;

    if (newSize == 0) {
        unsigned flags = packed >> 30;
        if (flags) {
            if ((static_cast<unsigned char>(flags >> 1) & 1) && capacity > newSize)
                return;
            if (flags & 1)
                return;
        }
        packedCapacity = packed & ~capacityMask;
        if (data)
            GMemory::Free(data);
        data = 0;
    } else if (newSize > (packed & capacityMask) || newSize <= capacity / 2) {
        FUN_00985E80(newSize + (newSize >> 2));
    }
}

struct GASArrayObject {
    char pad0[0x34];
    GArrayDataBase<Value*> values;

    void FUN_009B68D0(int start, int count);
};

// Releases a range of array values, shifts the remaining entries down, and resizes the array.
// FUNCTION: 0x009B68D0
void GASArrayObject::FUN_009B68D0(int start, int count)
{
    if (values.size) {
        for (int i = 0; i < count; ++i) {
            Value* value = values.data[start + i];
            if (value) {
                if (value->type >= 5)
                    value->FUN_00983360();
                GMemory::Free(value);
            }
        }
        for (int i = start + count; i < static_cast<int>(values.size); ++i) {
            values.data[i - count] = values.data[i];
            values.data[i] = 0;
        }
        values.Resize(values.size - count);
    }
}
