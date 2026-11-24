#include "ECBase/ECDynArray.h"
#include <d3d9.h>

// The shared cache declaration omits SetIndices; supplement its method declarations.
#define SetStreamSourceFreq SetIndices(void* index_buffer, bool force); void SetStreamSourceFreq
#include "D3DDriver/D3DVertexStreamDriver.h"  // verified class header (tools/adopt.py)
#undef SetStreamSourceFreq
extern "C" void __cdecl _invalid_parameter_noinfo();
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
    ECBase::ECDynArray<D3DVertexStreamDriver*> streams;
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
        reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)((*streams.GetOrDefault(i)), cache, (*ids.GetOrDefault(i)));
    }
    }
    cache->SetIndices(0, false);
}
