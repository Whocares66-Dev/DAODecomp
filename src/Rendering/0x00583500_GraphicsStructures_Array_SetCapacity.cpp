#include <xmmintrin.h>

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace GraphicsStructures {
class MeshParticle {
public:
    MeshParticle();
    ~MeshParticle() {}
    MeshParticle& operator=(const MeshParticle& o) {
        unk0 = o.unk0;
        unk10 = o.unk10;
        f20 = o.f20;
        f24 = o.f24;
        f28 = o.f28;
        f2c = o.f2c;
        f30 = o.f30;
        unk40 = o.unk40;
        f50 = o.f50;
        b54 = o.b54;
        return *this;
    }
    __m128 unk0;
    __m128 unk10;
    float f20, f24, f28, f2c, f30;
    int pad34[3];
    __m128 unk40;
    float f50;
    unsigned char b54;
    unsigned char pad55[11];
};

template<class T> class Array {
public:
    void SetCapacity(unsigned int n);
    T* data;
    unsigned int count;
    unsigned int capacity;
};
}

// FUNCTION: 0x00583500
template<class T> void GraphicsStructures::Array<T>::SetCapacity(unsigned int n)
{
    T* old = data;
    capacity = n;
    data = new T[n];
    for (unsigned int i = 0; i < count; ++i) {
        data[i] = old[i];
    }
    if (old != 0) {
        delete[] old;
    }
}

template void GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetCapacity(unsigned int n);
