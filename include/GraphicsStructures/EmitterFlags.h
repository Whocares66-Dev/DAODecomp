#pragma once

namespace GraphicsStructures
{
// Shared by ObjectNodeEmitterBlueprint (+0x130) and EmitterParameters (+0x00).
// ModelHierarchyReader fills these fields from the emitter and spawn volume options.
struct EmitterFlags
{
    unsigned char physicsEmitter : 1;
    unsigned char physicsObjectSpawnEmitter : 1;
    unsigned char birthratePerMeter : 1;
    unsigned char affectedByWind : 1;
    unsigned char followPath : 1;
    unsigned char linkParticles : 1;
    unsigned char hasSpawnVolume : 1;
    unsigned char spawnWithinVolume : 1;
    unsigned char invertSpawnNormals : 1;
    unsigned char updateOnlyWhenVisible : 1;
    unsigned char enableParticleCollisions : 1;
    unsigned char inheritVelocity : 1;
    unsigned char normalsAsDirection : 1;
    unsigned char objectSpaceAcceleration : 1;
    unsigned char hasTarget : 1;
    unsigned char spawnDirectionTracksTarget : 1;
    unsigned char killParticleWhenTargetHit : 1;
};
} // namespace GraphicsStructures
