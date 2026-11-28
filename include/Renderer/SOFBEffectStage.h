#pragma once
#include "Renderer/ISubmissionOperation.h"

#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FrameBufferEffects.h"
#pragma inline_depth(1)
#include "Renderer/FrameBufferStage.h"

namespace Renderer
{
class SOFBEffectStage : public ISubmissionOperation
{
  public:
    virtual ~SOFBEffectStage();          // slot 0, 0x004718C0
    virtual void Execute(void *objects); // override slot 1, matched, 0x00471830
    virtual int Get();
    SOFBEffectStage(wchar_t *, wchar_t *);
    FrameBufferEffect *eventGroup;  // +0xC own, 1 files; also: ? eventGroup (own, 1 files),
                                    // FrameBufferEventGroup* eventGroup_C (structs.csv, 1 files)
    FrameBufferStage *eventGroup10; // +0x10 own, 1 files; also: unsigned char
                                    // enabled (own, 1 files), ? eventGroup10
                                    // (own, 1 files), FrameBufferEventGroup*
                                    // eventGroup_10 (structs.csv, 1 files)
    unsigned char enabled;          // +0x14 own, 1 files; also: ? enabled (own, 1 files)
};
} // namespace Renderer
