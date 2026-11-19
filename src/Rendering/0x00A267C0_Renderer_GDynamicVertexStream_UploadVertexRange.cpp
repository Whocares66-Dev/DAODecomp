#include <string.h>

namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x08];
    int unk08;
    char pad1[0x14 - 0x0C];
    int unk14;
    void* LockVertices(int count, int stride);
    void UnlockVertices();
    bool UploadVertexRange(int firstVertex, int count);
};
}

// FUNCTION: 0x00A267C0
bool Renderer::GDynamicVertexStream::UploadVertexRange(int firstVertex, int count)
{
    void* dst = LockVertices(count, unk14);
    if (dst == 0) {
        return false;
    }
    memcpy(dst, (char*)unk08 + unk14 * firstVertex, unk14 * count);
    UnlockVertices();
    return true;
}
