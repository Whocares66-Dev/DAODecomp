#include "GraphicsStructures/RemoteMaterial.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {


class Object {
public:
    void* GetRemoteMaterialField(int channel, bool* unused);
private:
    int pad0[0x2F4 / 4];
    RemoteMaterial* remoteMaterial;
};
}

// FUNCTION: 0x00542A50
void* GraphicsStructures::Object::GetRemoteMaterialField(int channel, bool* unused)
{
    void* result = 0;
    if (remoteMaterial != 0)
        result = remoteMaterial->GetChannelField(channel);
    return result;
}
