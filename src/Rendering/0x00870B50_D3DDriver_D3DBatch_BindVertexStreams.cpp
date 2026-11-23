#include "D3DDriver/D3DBatch.h"

// FUNCTION: 0x00870B50
void D3DDriver::D3DBatch::BindVertexStreams(D3DStateCache* cache, unsigned int instances, unsigned int offset,
                                            unsigned int single, unsigned int unused)
{
    const VertexStreamBinding* binding = (const VertexStreamBinding*)single;
    if (binding != 0) {
        unsigned int streamOffset = offset;
        if (streamOffset == (unsigned int)-1)
            streamOffset = binding->offset;
        binding->stream->BindStream(cache, binding->number, streamOffset, binding->stride, instances, instances > 1);
        return;
    }
    unsigned int count = vertexStreams.size();
    for (unsigned int i = 0; i < count; ++i) {
        const ECBase::ECDynArray<int>& offsets = streamOffsets;
        int streamOffset = offset != (unsigned int)-1 ? offset : offsets[i];
        const ECBase::ECDynArray<int>& strides = streamStrides;
        const ECBase::ECDynArray<int>& numbers = streamNumbers;
        const ECBase::ECDynArray<D3DVertexStreamDriver*>& streams = vertexStreams;
        streams[i]->BindStream(cache, numbers[i], streamOffset, strides[i], instances, instances > 1);
    }
}
