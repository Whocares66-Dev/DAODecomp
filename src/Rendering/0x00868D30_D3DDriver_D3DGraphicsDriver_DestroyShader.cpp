#include "D3DDriver/D3DGraphicsDriver.h"
namespace D3DDriver {
class D3DShaderObject {
public:
    virtual void unk0(int flags);
    virtual int unk4();
};

}

// FUNCTION: 0x00868D30
void D3DDriver::D3DGraphicsDriver::DestroyShader(void* shader_)
{
    D3DShaderObject* shader = (D3DShaderObject*)shader_;
    int r = shader->unk4();
    if (r == 1)
        shader->unk0(1);
    else
        shader->unk0(1);
}
