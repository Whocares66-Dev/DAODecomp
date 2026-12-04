#pragma once
#include "Renderer/ISubmissionOperation.h"

#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FrameBufferEffects.h"
#pragma inline_depth(1)

namespace Renderer
{
class SOFBEffectStage : public ISubmissionOperation
{
  public:
    virtual ~SOFBEffectStage();          // slot 0, 0x004718C0
    virtual void Execute(void *objects); // override slot 1, matched, 0x00471830
    virtual int Get();
    SOFBEffectStage(wchar_t *, wchar_t *);
    FrameBufferEffect *eventGroup;  // +0xC
    FrameBufferStage *eventGroup10; // +0x10
    unsigned char enabled;          // +0x14
};
} // namespace Renderer
