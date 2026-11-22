#include <d3d9.h>

// The shared cache declaration omits SetIndices; supplement its method declarations.
#define SetStreamSourceFreq SetIndices(void* index_buffer, bool force); void SetStreamSourceFreq
#include "D3DDriver/D3DVertexStreamDriver.h"  // verified class header (tools/adopt.py)
#undef SetStreamSourceFreq
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
    __forceinline T& At(unsigned n) { if (n < size()) return (*this)[n]; return s_default; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned n) { if (n < this->size()) return (*this)[n]; return s_default; }
};
}
namespace D3DDriver {
// Retain the caller's legacy ECX argument; ResetFrequency itself ignores it.
typedef void (__thiscall *ResetFrequencyCall)(D3DVertexStreamDriver*, D3DStateCache*, int);

struct StreamBinding {
    D3DVertexStreamDriver* driver;
    int stream;
};

class D3DBatchIndex {
public:
    int pad0[0x20/4];
    std::vector<D3DVertexStreamDriver*> streams;
    ECBase::ECDynArray<int> ids;

    void UnbindStreams(D3DStateCache* volatile cache, StreamBinding* binding, int unused);
};
}

// FUNCTION: 0x00870C90
void D3DDriver::D3DBatchIndex::UnbindStreams(D3DStateCache* volatile cache, StreamBinding* binding, int unused)
{
    if (binding != 0) {
        reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)(binding->driver, cache, binding->stream);
    } else {
    unsigned count = streams.size();
    for (unsigned i = 0; i < count; ++i) {
        reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)(streams.At(i), cache, ids.At(i));
    }
    }
    cache->SetIndices(0, false);
}
