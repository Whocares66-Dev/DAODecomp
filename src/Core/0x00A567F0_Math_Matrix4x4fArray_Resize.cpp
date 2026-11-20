void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (*dtor)(void*));

namespace Stub {
    void NoOp(void* self);
}

namespace ECMemory {
    void operator_delete(void* p);
}

namespace Math {
class Matrix4x4f {
public:
    int pad[16];
    Matrix4x4f();
    ~Matrix4x4f();
};

class Matrix4x4fArray {
public:
    Matrix4x4f* data;
    unsigned int count;
    void Clear();
    void Resize(unsigned int count);
};
}

// FUNCTION: 0x00A567F0
void Math::Matrix4x4fArray::Resize(unsigned int count)
{
    if (count > 0) {
        Math::Matrix4x4f* newData = new Math::Matrix4x4f[count];
        unsigned int n = this->count;
        if (count < n) {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i) {
            newData[i] = this->data[i];
        }
        if (this->data != 0) {
            unsigned int* base = (unsigned int*)((char*)this->data - 4);
            __ehvec_dtor(this->data, 0x40, base[0], Stub::NoOp);
            ECMemory::operator_delete((void*)base);
        }
        this->count = count;
        this->data = newData;
    } else {
        Clear();
    }
}
