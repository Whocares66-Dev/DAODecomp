#include <d3d9.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }

    __forceinline T& at(unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return *(first + index);
    }
    __forceinline T& operator[](unsigned index) {
        if (index < size())
            return at(index);
        return s_default;
    }
};
}

namespace D3DDriver {
class D3DVertexStreamDriver {
public:
    virtual ~D3DVertexStreamDriver();
    virtual void GetMemoryFootprint(unsigned*, unsigned*);
    virtual void* Lock(unsigned, unsigned, unsigned);
    virtual void Unlock();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual IDirect3DVertexBuffer9* GetNativeVertexBuffer();
};

class D3DBatch {
    char pad0[0x1c];
    std::vector<D3DVertexStreamDriver*> vertexStreams;


public:
    virtual IDirect3DVertexBuffer9* GetVertexStreamBuffer(unsigned index);
};
}

// FUNCTION: 0x008709B0
IDirect3DVertexBuffer9* D3DDriver::D3DBatch::GetVertexStreamBuffer(unsigned index)
{
    return vertexStreams[index]->GetNativeVertexBuffer();
}
