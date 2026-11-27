// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"

extern const GASNameFunction DAT_00B4DB6C[];
template <>
GASPrototype<GASButtonObject>::GASPrototype(GASStringContext *, GASObject *,
                                            const GASFunctionRef &);
template <>
void GASPrototype<GASButtonObject>::InitFunctionMembers(GASStringContext *,
                                                        const GASNameFunction *,
                                                        GASObject *);

// FUNCTION: 0x009722C0
GASButtonProto::GASButtonProto(GASStringContext *context, GASObject *prototype,
                               const GASFunctionRef &constructor)
    : GASPrototype<GASButtonObject>(context, prototype, constructor) {
  InitFunctionMembers(context, DAT_00B4DB6C, prototype);
  SetMemberRaw(
      context, context->GetBuiltin(GASBuiltin_useHandCursor), GASValue(true),
      GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
}

// FUNCTION: 0x009BA9C0 GASPrototype<GASButtonObject>::AddInterface
