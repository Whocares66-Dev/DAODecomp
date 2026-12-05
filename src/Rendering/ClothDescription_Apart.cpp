
#include <vector>
namespace GraphicsStructures
{
class ClothAttachment;
}
template <> std::vector<GraphicsStructures::ClothAttachment>::~vector();
#include "GraphicsStructures/ClothDescription.h"
#include "Physics/MemoryStream.h"

__forceinline void GraphicsStructures::ClothDescription::SetDefaults()
{
    unk00 = 0.0f;
    unk04 = 0.0f;
    unk08 = 0.0f;
    unk10 = 0.0f;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk1c = 1.0f;
    thickness = 0.01f;
    solverIterations = 5;
    density = 1.0f;
    bendingStiffness = 1.0f;
    stretchingStiffness = 1.0f;
    dampingCoefficient = 0.5f;
    friction = 0.5f;
    pressure = 1.0f;
    tearFactor = 1.5f;
    collisionResponseCoefficient = 0.2f;
    attachmentResponseCoefficient = 0.2f;
    attachmentTearFactor = 1.5f;
    externalAccelerationX = 0.0f;
    externalAccelerationY = 0.0f;
    externalAccelerationZ = 0.0f;
    unk68 = 2;
    groupsMaskBits = 0;
    wakeUpCounter = 0.3999999761581421f;
    flags = 0;
    unk74 = 0;
    sleepLinearVelocity = -1.0f;
    windEnabled = 1;
    windSpace = 0;
    windDirectionX = 1.0f;
    windDirectionY = 0.0f;
    windDirectionZ = 0.0f;
    windChannelResponse = 0.0f;
    windChannelRateLimit = 0.0f;
    windStrength = 0.0f;
    gustStrengthMin = 0.0f;
    gustStrengthMax = 0.0f;
    gustDurationMin = 0.0f;
    gustDurationMax = 0.0f;
    gustIntervalMin = 0.0f;
    gustIntervalMax = 0.0f;
    gustDirectionChange = 0.0f;
    gustAxisRatioX = 0.0f;
    gustAxisRatioY = 0.0f;
    gustAxisRatioZ = 0.0f;
    scaleStrengthByWorldWind = 1;
    useWorldWindDirection = 1;
    worldWindSamplePeriod = 10000.0f;
    useWorldWindParameters = 1;
}

// FUNCTION: 0x0058E460
GraphicsStructures::ClothDescription::ClothDescription() : attachments((SetDefaults(), 0)), clothMeshStream(0)
{
}
