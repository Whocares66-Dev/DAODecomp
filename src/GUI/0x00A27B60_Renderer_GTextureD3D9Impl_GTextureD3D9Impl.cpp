#include "Multithreading/SynchSafePointer.h"

class GTextureImplNode
{
  public:
    GTextureImplNode(void *list);
    virtual ~GTextureImplNode();
    char pad4[0x18];
};

namespace Renderer
{
class GTextureD3D9Impl : public GTextureImplNode
{
  public:
    GTextureD3D9Impl(void *renderer);
    virtual ~GTextureD3D9Impl();
    int field_0x1C;
    int field_0x20;
    int field_0x24;
    float field_0x28;
    float field_0x2C;
    float field_0x30;
    float field_0x34;
    Multithreading::SynchSafePointer<void> field_0x38; // +0x38, 8 bytes
    void *field_0x40;
};
} // namespace Renderer

// FUNCTION: 0x00A27B60
Renderer::GTextureD3D9Impl::GTextureD3D9Impl(void *renderer)
    : GTextureImplNode((char *)renderer + 0x400), field_0x28(0.0f), field_0x2C(0.0f), field_0x30(1.0f), field_0x34(1.0f)
{
    field_0x1C = (int)renderer;
    field_0x24 = 0;
    field_0x20 = 0;
    field_0x38 = (void *)0;
    field_0x40 = 0;
}
