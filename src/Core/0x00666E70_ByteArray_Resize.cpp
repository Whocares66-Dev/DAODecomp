void* operator_new(unsigned int size);
void* __cdecl memset(void* dst, int value, unsigned int count);
void __cdecl operator_delete(void* p);

namespace Core {
class PointerArray {
public:
    unsigned char* data;
    unsigned int size;
    void Free();
};
}

class ByteArray : public Core::PointerArray {
public:
    void Resize(unsigned int count);
};

// FUNCTION: 0x00666E70
void ByteArray::Resize(unsigned int count) {
    unsigned char* dst;
    if (count > 0) {
        dst = new unsigned char[count]();
        unsigned int i;
        unsigned int n = size;
        if (count < n) {
            n = count;
        }
        i = 0;
        while (i < n) {
            dst[i] = data[i];
            ++i;
        }
        operator_delete(data);
        data = dst;
        size = count;
    } else {
        Core::PointerArray::Free();
    }
}


