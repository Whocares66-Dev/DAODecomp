#include "D3DDriver/D3DGraphicsDriver.h"
namespace D3DDriver {
class D3DStream {
public:
    virtual void Destroy(int freeMemory);
    virtual unsigned char GetFlags();
};

}

// FUNCTION: 0x008688C0
void D3DDriver::D3DGraphicsDriver::DestroyStream(Graphics::RenderStream* stream_)
{
    D3DStream* stream = (D3DStream*)stream_;
    if (stream->GetFlags() & 2)
        stream->Destroy(1);
    else
        stream->Destroy(1);
}
