#include <vector>
#include "Renderer/VertexStreamList.h"


namespace Renderer {

struct VertexStream {
    unsigned int index;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
};


}

// FUNCTION: 0x0053BBE0
void __stdcall AddStream(unsigned int streamIndex, unsigned int unused, std::vector<Renderer::VertexStream>& streams)
{
    Renderer::VertexStream s;
    s.index = streamIndex;
    s.unkC = unused;
    s.unk4 = 0;
    s.unk8 = 0;
    streams.push_back(s);
}
