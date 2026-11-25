#include "GraphicsStructures/ObjectNodeEmitterGroup.h"

// FUNCTION: 0x0053D7F0
GraphicsStructures::ObjectNodeEmitterGroup::ObjectNodeEmitterGroup(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNode(owner, blueprint), unk1AC(0), head(0.0f, 0.0f, 0.0f), unk200(0.0f, 0.0f, 0.0f),
      unk210(0.0f, 0.0f, 0.0f, 1.0f), unk220(0.0f, 0.0f, 0.0f), unk230(0.0f, 0.0f, 0.0f), emitters(0)
{
}
