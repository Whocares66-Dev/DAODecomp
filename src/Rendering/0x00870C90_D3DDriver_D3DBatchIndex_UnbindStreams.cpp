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
#include <intrin.h>
namespace D3DDriver {
class D3DStateCache {
public:
    void SetIndices(void* index_buffer, bool force);
};

class D3DVertexStreamDriver {
public:
    void ResetFrequency(D3DStateCache* cache, int stream);
};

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
        binding->driver->ResetFrequency(cache, binding->stream);
    } else {
    unsigned count = streams.size();
    for (unsigned i = 0; i < count; ++i) {
        streams.At(i)->ResetFrequency(cache, ids.At(i));
    }
    }
    cache->SetIndices(0, false);
}
