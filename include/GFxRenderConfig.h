#pragma once
class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); void SetRefCountMode(int) throw(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxState : public GRefCountBase<GFxState> { public: int unk04,unk08,unk0C,unk10; GFxState() { unk10=1; SetRefCountMode(1); } virtual ~GFxState(); };
struct RenderCaps { int a, b, c, d; };
class GRenderer { public: virtual void unused(); virtual void GetRenderCaps(RenderCaps* caps); int unk04; struct RefVTable { void (__thiscall *AddRef)(GRenderer*); void (__fastcall *Release)(GRenderer*, int); } *refVtable; };
struct Cfg { volatile float b; Cfg() : b(1.0f) {} };
struct Zero { GRenderer* p; Zero() : p(0) {} operator GRenderer*() const { return p; } GRenderer* operator->() const { return p; } Zero& operator=(GRenderer* v) { p=v; return *this; } };
class GFxRenderConfig : public GFxState { public: GFxRenderConfig(); GFxRenderConfig(void* a, int b, int c); virtual ~GFxRenderConfig(); void SetRenderer(GRenderer* renderer); Zero renderer; Cfg cfg; void* unk1C; float unk20; int unk24, unk28; };

