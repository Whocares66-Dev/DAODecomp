#pragma once
#include "Renderer/ISubmissionOperation.h"

#include "ECBase/ECString.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FrameBufferEffects.h"

namespace Renderer
{
class SOFBEffectStage : public ISubmissionOperation
{
  public:
    virtual ~SOFBEffectStage(); // slot 0, 0x004718C0
    virtual void Execute(
        ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes); // override slot 1, matched, 0x00471830
    virtual int Get();
    SOFBEffectStage(wchar_t *, wchar_t *);
    FrameBufferEffect *eventGroup;  // +0xC
    FrameBufferStage *eventGroup10; // +0x10
    unsigned char enabled;          // +0x14
};
} // namespace Renderer
