#include "GraphicsStructures/ObjectNodeBone.h"

// FUNCTION: 0x005B08E0
void GraphicsStructures::ObjectNodeBoneBlueprint::GetMemoryFootprint(int *a,
                                                                     int *b) {
  int *pa = a;
  int *pb = b;
  *pa = 0;
  *pb = 0;
  *pa += 0x200;
  ObjectNodeBlueprint::GetMemoryFootprint((int *)&a, (int *)&b);
  *pa += (int)a;
  *pb += (int)b;
}

// FUNCTION: 0x005B09A0
GraphicsStructures::ObjectNode *
GraphicsStructures::ObjectNodeBoneBlueprint::Instantiate(
    char **arenaCursor, void *context, Object *owner, Object *crustTarget,
    ObjectBlueprint *objectBlueprint, int *readerWord) {
  Object *own = owner;
  char **cursor = arenaCursor;

  ObjectNode *node =
      &((ObjectNodeBone *)*cursor)->ObjectNodeBone::ObjectNodeBone(own, this);
  *cursor += sizeof(ObjectNodeBone);
  InitNode(own, context, node, readerWord);
  node->instantiated = 1;
  if (boneIndex >= 0)
    own->RegisterBoneNode(boneIndex, node);
  else
    own->RegisterBoneNode(-1, node);

  unsigned count = children.size();
  for (unsigned i = 0; i < count; ++i) {
    ObjectNode *child = children[i]->Instantiate(
        cursor, context, own, crustTarget, objectBlueprint, readerWord);
    if (child)
      node->AddChild(child);
  }
  return node;
}
