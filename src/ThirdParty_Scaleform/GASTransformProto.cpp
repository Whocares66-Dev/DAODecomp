// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxTransform.h"

// Defines the enumerable transform properties on the prototype.
// FUNCTION: 0x009C47B0
GASTransformProto::GASTransformProto(GASStringContext *psc,
                                     GASObject *prototype,
                                     const GASFunctionRef &constructor)
    : GASPrototype<GASTransformObject>(psc, prototype, constructor) {
  GASValue undefVal;
  GASObject::SetMemberRaw(psc, psc->CreateConstString("matrix"), undefVal,
                          GASPropFlags::PropFlag_DontDelete);
  GASObject::SetMemberRaw(
      psc, psc->CreateConstString("concatenatedMatrix"), undefVal,
      GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
  GASObject::SetMemberRaw(psc, psc->CreateConstString("colorTransform"),
                          undefVal, GASPropFlags::PropFlag_DontDelete);
  GASObject::SetMemberRaw(
      psc, psc->CreateConstString("concatenatedColorTransform"), undefVal,
      GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_ReadOnly);
  GASObject::SetMemberRaw(psc, psc->CreateConstString("pixelBounds"), undefVal,
                          GASPropFlags::PropFlag_DontDelete);
}
