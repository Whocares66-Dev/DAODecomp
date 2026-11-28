#include "Multithreading/SynchSafePointer.h"
// Candidate for 0x00A283B0 Renderer::GTextureD3D9Impl::~GTextureD3D9Impl.
// Check: python tools/daocheck.py <this file>

namespace Multithreading
{
}

class GTextureImplNode
{
  public:
    virtual ~GTextureImplNode();
};

namespace Renderer
{
class GTextureD3D9Impl : public GTextureImplNode
{
  public:
    char pad4[0x34];
    Multithreading::SynchSafePointer<int> field_0x38;
    virtual ~GTextureD3D9Impl();
    void ReleaseTexture();
};
} // namespace Renderer

// FUNCTION: 0x00A283B0
Renderer::GTextureD3D9Impl::~GTextureD3D9Impl()
{
    ReleaseTexture();
}
