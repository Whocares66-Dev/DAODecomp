namespace Math {
struct Vector4f {
    float v[4];
};
}

namespace Stub {
void NoOp(void*);
}

void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (*dtor)(void*));
void operator_delete(void* p);

namespace ECBase {
template<class T> class ECDynArray {
public:
    ~ECDynArray();
    T* data;
};
}

// FUNCTION: 0x00A59F80
ECBase::ECDynArray<Math::Vector4f>::~ECDynArray()
{
    Math::Vector4f* p = data;
    if (p != 0) {
        unsigned int n = ((unsigned int*)p)[-1];
        char* alloc = (char*)p - 4;
        __ehvec_dtor(p, 0x10, n, Stub::NoOp);
        operator_delete(alloc);
    }
}
