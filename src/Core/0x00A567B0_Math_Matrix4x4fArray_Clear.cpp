// Candidate for 0x00A567B0 Math::Matrix4x4fArray::Clear.

void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (*dtor)(void*));

namespace Stub {
    void NoOp(void* self);
}

namespace ECMemory {
    void operator_delete(void* p);
}

namespace Math {
class Matrix4x4fArray {
public:
    void* data;
    unsigned int count;
    void Clear();
};
}

// FUNCTION: 0x00A567B0
void Math::Matrix4x4fArray::Clear()
{
    if (this->data != 0) {
        unsigned int* base = (unsigned int*)((char*)this->data - 4);
        __ehvec_dtor(this->data, 0x40, base[0], Stub::NoOp);
        ECMemory::operator_delete((void*)base);
    }
    this->data = 0;
    this->count = 0;
}
