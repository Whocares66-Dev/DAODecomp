// Candidate for 0x00A1ECB0 Renderer::GraphicsCommandRing::SkipBytes.

namespace Renderer {
class GraphicsCommandRing {
public:
    void SkipBytes(unsigned int byteCount);
private:
    int pad0[0x600004 / 4];
public:
    void* readCursor;
};
}

// FUNCTION: 0x00A1ECB0
void Renderer::GraphicsCommandRing::SkipBytes(unsigned int byteCount)
{
    unsigned int rem = byteCount & 3;
    int pad = 0;
    if (rem > 0) {
        pad = 4 - rem;
    }
    this->readCursor = (void*)((int)this->readCursor + pad + byteCount);
}
