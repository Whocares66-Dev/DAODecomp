// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMouse.h"
#include "gfx/GASImeProto.h"

// FUNCTION: 0x009C0840 GASPrototype<GASMouse,GASEnvironment>::GASPrototype
template GASPrototype<GASMouse, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);

// FUNCTION: 0x009CAF70 GASPrototype<GASIme,GASEnvironment>::GASPrototype
template GASPrototype<GASIme, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
