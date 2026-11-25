#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"

// FUNCTION: 0x00549800
void GraphicsStructures::Object::TriggerEmitterBurst(const wchar_t* name) {
 if (!*name) {
  for (ObjectNodeEmitter** i = emitters.Begin(); i != emitters.End(); ++i)
   if ((*i)->unk414 == 1) (*i)->b410 = true;
 } else {
  for (ObjectNodeEmitter** i = emitters.Begin(); i != emitters.End(); ++i)
   if ((*i)->unk414 == 1 && ((ECBase::ECString*)(*i)->GetName())->EqualsNoCase(name) == 1) (*i)->b410 = true;
 }
}
