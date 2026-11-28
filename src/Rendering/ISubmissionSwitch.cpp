#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSShadowsEnabled : public ISubmissionSwitch
{
  public:
    SSShadowsEnabled() : unk04(0)
    {
    }
    virtual ~SSShadowsEnabled();
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
} // namespace Renderer

namespace Renderer
{
class SSFBEffectsEnabled : public ISubmissionSwitch
{
  public:
    SSFBEffectsEnabled() : unk04(0)
    {
    }
    virtual ~SSFBEffectsEnabled();
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
} // namespace Renderer

// From src/Rendering/0x0046F680_Renderer_ISubmissionSwitch_Create.cpp
// FUNCTION: 0x0046F680
void *Renderer::ISubmissionSwitch::Create(int type)
{
    ISubmissionSwitch *result = 0;
    switch (type)
    {
    case 0:
        result = new SSShadowsEnabled();
        break;
    case 1:
        result = new SSFBEffectsEnabled();
        break;
    }
    return result;
}
