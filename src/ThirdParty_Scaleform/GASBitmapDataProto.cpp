// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBitmapData.h"

template <>
GASPrototype<GASBitmapData>::GASPrototype(GASStringContext *, GASObject *,
                                          const GASFunctionRef &);
template <>
void GASPrototype<GASBitmapData>::InitFunctionMembers(GASStringContext *,
                                                      const GASNameFunction *,
                                                      GASObject *);
extern const GASNameFunction DAT_00B501A8[];

// FUNCTION: 0x009A5C50
GASBitmapDataProto::GASBitmapDataProto(GASStringContext *sc,
                                       GASObject *prototype,
                                       const GASFunctionRef &constructor)
    : GASPrototype<GASBitmapData>(sc, prototype, constructor) {
  InitFunctionMembers(sc, DAT_00B501A8, prototype);
}

// FUNCTION: 0x009B9590 GASPrototype<GASBitmapData>::GetMemberRaw
