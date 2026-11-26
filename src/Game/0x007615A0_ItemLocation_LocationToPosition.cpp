#include "ItemLocation.h"
struct Vector3 {
    float x;
    float y;
    float z;
    struct Zero {
        static Vector3 s_vector;
        static unsigned int s_guard;
    };
};



// FUNCTION: 0x007615A0
void* ItemLocation::LocationToPosition(void* outVector, void* locationIn)
{
    if ((Vector3::Zero::s_guard & 1) == 0) {
        Vector3::Zero::s_guard = Vector3::Zero::s_guard | 1;
        Vector3::Zero::s_vector.x = 0;
        Vector3::Zero::s_vector.y = 0;
        Vector3::Zero::s_vector.z = 0;
    }
    Vector3* __restrict out = (Vector3*)outVector;
    out->x = Vector3::Zero::s_vector.x;
    out->y = Vector3::Zero::s_vector.y;
    out->z = Vector3::Zero::s_vector.z;
    return outVector;
}
