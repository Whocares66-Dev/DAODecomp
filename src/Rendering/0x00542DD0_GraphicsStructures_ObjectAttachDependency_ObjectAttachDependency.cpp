namespace Math
{
struct Vector4f
{
    float x, y, z, w;
    static void *UnitW();
    // Inline form keeps the UnitW function-local statics in their real scope.
    static __forceinline Vector4f &UnitW(int)
    {
        static unsigned int s_guard;
        static Vector4f s_vector;
        if (!(s_guard & 1))
        {
            s_guard |= 1;
            s_vector.x = 0.0f;
            s_vector.y = 0.0f;
            s_vector.z = 0.0f;
            s_vector.w = 1.0f;
        }
        return s_vector;
    }
};
} // namespace Math

#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x00542DD0
GraphicsStructures::ObjectAttachDependency::ObjectAttachDependency(Object *childObject)
{
    follower = childObject;
    const Math::Vector4f &t = Math::Vector4f::UnitW(0);
    offsetTranslation[0] = t.x;
    offsetTranslation[1] = t.y;
    offsetTranslation[2] = t.z;
    offsetTranslation[3] = t.w;
    float *p = (float *)Math::Vector4f::UnitW();
    offsetRotation[0] = p[0];
    offsetRotation[1] = p[1];
    offsetRotation[2] = p[2];
    offsetRotation[3] = p[3];
}
