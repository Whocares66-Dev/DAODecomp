#include "ECBase/ECDynArray.h"
#include "D3DDriver/D3DVertexStreamDriver.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace D3DDriver { class D3DBatch; }
class D3DDriver::D3DBatch {
public:
    int pad0[0x20 / 4];
    ECBase::ECDynArray<D3DVertexStreamDriver*> vertexStreams;
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
// FUNCTION: 0x00870AE0
void D3DDriver::D3DBatch::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    for (unsigned i = 0; i < vertexStreams.size(); ++i)
        { D3DVertexStreamDriver* const& stream = (*vertexStreams.GetOrDefault(i)); stream->CollectResourceFootprint(tally); }
}

