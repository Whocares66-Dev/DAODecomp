#include <d3d9.h>
#include "D3DDriver/D3DVertexStreamDriver.h"  // verified class header (tools/adopt.py)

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
class D3DBatch {
    char pad0[0x1c];
    std::vector<D3DVertexStreamDriver*> vertexStreams;


public:
    virtual IDirect3DVertexBuffer9* GetVertexStreamBuffer(unsigned index);
};
}

__forceinline IDirect3DVertexBuffer9* GetNativeVertexBuffer(D3DDriver::D3DVertexStreamDriver* stream)
{
    typedef IDirect3DVertexBuffer9* (__thiscall *Getter)(D3DDriver::D3DVertexStreamDriver*);
    return reinterpret_cast<Getter>((*reinterpret_cast<void***>(stream))[7])(stream);
}

// FUNCTION: 0x008709B0
IDirect3DVertexBuffer9* D3DDriver::D3DBatch::GetVertexStreamBuffer(unsigned index)
{
    return GetNativeVertexBuffer(vertexStreams[index]);
}
