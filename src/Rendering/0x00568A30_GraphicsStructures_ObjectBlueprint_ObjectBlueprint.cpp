#include "GraphicsStructures/ObjectBlueprint.h"

// FUNCTION: 0x00568A30
GraphicsStructures::ObjectBlueprint::ObjectBlueprint()
    : meshNames(0), meshes(0), rootNodeBlueprint(0), faceFxActor(0), unk6C(1), instanceCount(0), intArraySize(0),
      sortExportValues(false), exportValueCount(0), exports(0), hasRemoteMaterial(false),
      remoteMaterialInvertFresnel(false), remoteMaterialFresnelFalloff(1.0f),
      remoteMaterialTint(1.0f, 1.0f, 1.0f, 1.0f), remoteMaterialAlpha(0.0f), presimulateTime(0.0f),
      boxMin(0.0f, 0.0f, 0.0f, 0.0f), boxMax(0.0f, 0.0f, 0.0f, 0.0f), unk100(0.0f), unk104(0)
{
}
