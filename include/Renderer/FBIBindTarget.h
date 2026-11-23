#pragma once
#pragma push_macro("FrameBufferInstruction")
#ifdef FrameBufferInstruction
// The legacy caller has already included the canonical base under its own name.
#undef FrameBufferInstruction
#define FBI_BIND_TARGET_CANONICAL_SLOTS
#include "Renderer/FrameBufferInstruction.h"
#else
// Preserve the base initialization helper used by this owner.
#define public public: FrameBufferInstruction() : enabled(0), unk8(10) {} public
#define _purecall Execute
#include "Renderer/FrameBufferInstruction.h"
#undef _purecall
#undef public
#endif
#include <windows.h>
namespace Renderer {
inline FrameBufferInstruction::~FrameBufferInstruction() {}
}
struct RenderObj {
 virtual void v0(); virtual void Run(unsigned, unsigned, unsigned, unsigned, float, float);
 virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
 virtual float Slot7(); virtual float Slot8();
};
struct RenderView {
 virtual void v0(); virtual int GetW(); virtual int GetH();
 unsigned v4() { return GetW(); } unsigned v8() { return GetH(); }
 char pad4[12]; RenderObj* field10;
};
struct RenderTarget { char pad0[0x28]; char unk28; char pad1[0x54-0x29]; RenderView* view54; };
namespace Renderer {
struct ViewScaler { virtual void v0(); virtual int v4(); virtual int v8(); };
struct RenderOwner { int pad0[0x54/4]; ViewScaler* scaler; };
struct FieldObj {
 virtual void v0(); virtual void v4(unsigned, unsigned, unsigned, unsigned, float, float);
 virtual void v8(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
 virtual float v1C(); virtual float v20();
};
class FBIBindTarget : public FrameBufferInstruction {
public:
 union { int field0C; unsigned slotC; };
 union { RenderTarget* target10; RenderOwner* field10; };
 union { bool field14; unsigned char flag14; };
 union { RenderObj* field18; FieldObj* refreshField18; };
 FBIBindTarget(RenderTarget*, int, int);
 virtual ~FBIBindTarget();
#ifdef FBI_BIND_TARGET_CANONICAL_SLOTS
 virtual void _purecall() { Execute(); }
 void Execute();
#undef FBI_BIND_TARGET_CANONICAL_SLOTS
#else
 virtual void Execute();
#endif
 virtual void Refresh();
};
}
#pragma pop_macro("FrameBufferInstruction")
