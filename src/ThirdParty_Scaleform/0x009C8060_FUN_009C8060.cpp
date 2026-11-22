#include <string.h>
struct GASEnvironment;
struct GASValue { double FUN_00983A20(GASEnvironment*); };
struct TextRef { const char** text; bool FUN_0091F920(const char*); };
int FUN_0092A970(double);
struct GASObject { char pad[0x20]; bool vfunction5(GASEnvironment*, TextRef*, GASValue*, int); };
struct GASColorTransformObject : GASObject { float redMultiplier, redOffset, greenMultiplier, greenOffset, blueMultiplier, blueOffset, alphaMultiplier, alphaOffset; bool FUN_009C8060(GASEnvironment*, TextRef*, GASValue*, int); };
// Sets color transform properties from script values.
// FUNCTION: 0x009C8060
bool GASColorTransformObject::FUN_009C8060(GASEnvironment* env, TextRef* name, GASValue* value, int flags) {
 if (!strcmp(*name->text, "redMultiplier")) { redMultiplier = (float)value->FUN_00983A20(env); return true; }
 if (!strcmp(*name->text, "greenMultiplier")) { greenMultiplier = (float)value->FUN_00983A20(env); return true; }
 if (!strcmp(*name->text, "blueMultiplier")) { blueMultiplier = (float)value->FUN_00983A20(env); return true; }
 if (name->FUN_0091F920("alphaMultiplier")) { alphaMultiplier = (float)value->FUN_00983A20(env); return true; }
 if (name->FUN_0091F920("redOffset")) { redOffset = (float)value->FUN_00983A20(env); return true; }
 if (name->FUN_0091F920("greenOffset")) { greenOffset = (float)value->FUN_00983A20(env); return true; }
 if (name->FUN_0091F920("blueOffset")) { blueOffset = (float)value->FUN_00983A20(env); return true; }
 if (name->FUN_0091F920("alphaOffset")) { alphaOffset = (float)value->FUN_00983A20(env); return true; }
 if (name->FUN_0091F920("rgb")) {
  redMultiplier = 0.0f; greenMultiplier = 0.0f; blueMultiplier = 0.0f;
  unsigned r=0,g=0,b=0;
  if (!(char)FUN_0092A970(value->FUN_00983A20(env))) { unsigned color = (unsigned)value->FUN_00983A20(env); r=(color>>16)&255; g=(color>>8)&255; b=color&255; }
  redOffset=(float)r; greenOffset=(float)g; blueOffset=(float)b; return true;
 }
 return GASObject::vfunction5(env,name,value,flags);
}



