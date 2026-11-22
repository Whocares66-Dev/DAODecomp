#pragma once

#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
#define std StageHeaderStd
#include "Renderer/FrameBufferStage.h"
#undef std
#define std EffectsHeaderStd
#define ECBase EffectsHeaderECBase
#include "Renderer/FrameBufferEffects.h"
#undef ECBase
#undef std
#pragma inline_depth(1)
#include "Renderer/FrameBufferEventGroup.h"  // verified class header (tools/adopt.py)

namespace Renderer {
class ISubmissionOperation { public: ISubmissionOperation(void*); virtual ~ISubmissionOperation() {} virtual void Execute(void*); virtual void ExecuteOnObject(); virtual void Get(); };
}

namespace Renderer {
class SOFBEffectStage : public Renderer::ISubmissionOperation {
public:
    virtual ~SOFBEffectStage();  // slot 0, 0x004718C0
    virtual void Execute(void* objects);  // override slot 1, matched, 0x00471830
    virtual void Get();
    SOFBEffectStage(wchar_t*, wchar_t*);
    char pad_0000[0x8];  // +0x0 unproven
    FrameBufferEffect* eventGroup;  // +0xC own, 1 files; also: ? eventGroup (own, 1 files), FrameBufferEventGroup* eventGroup_C (structs.csv, 1 files)
    FrameBufferStage* eventGroup10;  // +0x10 own, 1 files; also: unsigned char enabled (own, 1 files), ? eventGroup10 (own, 1 files), FrameBufferEventGroup* eventGroup_10 (structs.csv, 1 files)
    unsigned char enabled;  // +0x14 own, 1 files; also: ? enabled (own, 1 files)
};
}
