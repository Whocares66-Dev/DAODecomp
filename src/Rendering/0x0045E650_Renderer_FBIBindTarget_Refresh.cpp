namespace Renderer {
class FrameBufferEffects { public: static float s_viewportScaleX, s_viewportScaleY; static unsigned s_mainWidth, s_mainHeight; };
class FrameBufferInstruction { public: virtual ~FrameBufferInstruction() {} virtual void Execute() = 0; virtual void Refresh(); };
struct ViewScaler { virtual void v0(); virtual int v4(); virtual int v8(); };
struct RenderOwner { int pad0[0x54/4]; ViewScaler* scaler; };
struct ScaleTarget { virtual void v0(); virtual unsigned v4(); virtual unsigned v8(); };
struct FieldObj {
 virtual void v0();
 virtual void v4(unsigned width, unsigned height, unsigned x, unsigned y, float a, float b);
 virtual void v8(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
 virtual float v1C(); virtual float v20();
};
class FBIBindTarget : public FrameBufferInstruction {
public: int unk4[3]; RenderOwner* field10; int unk14; FieldObj* field18;
 virtual ~FBIBindTarget(); virtual void Execute(); virtual void Refresh();
};
}
extern Renderer::ScaleTarget* g_mainRenderTarget;
// FUNCTION: 0x0045E650
void Renderer::FBIBindTarget::Refresh() {
 RenderOwner* owner = field10;
 if (owner) {
  ViewScaler* s = owner->scaler;
  if (field18) {
   float sy = FrameBufferEffects::s_viewportScaleY;
   float sx = FrameBufferEffects::s_viewportScaleX;
   unsigned h = FrameBufferEffects::s_mainHeight;
   unsigned a = g_mainRenderTarget->v8();
   unsigned w = FrameBufferEffects::s_mainWidth;
   unsigned b = g_mainRenderTarget->v4();
   field18->v4((unsigned)((float)s->v4() * ((float)w / (float)b)),
               (unsigned)((float)s->v8() * ((float)h / (float)a)),
               (unsigned)((float)s->v4() * sx),
               (unsigned)((float)s->v8() * sy),
               field18->v1C(), field18->v20());
  }
 }
}
