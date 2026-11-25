// Candidate for 0x006C2360 CameraRig::GetOrbitRadius. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"
class OrbitRecord {
public:
    char pad0[0x30];
    float radiusA;
    float pad1[3];
    float radiusB;
};


// FUNCTION: 0x006C2360
float CameraRig::GetOrbitRadius(OrbitRecord* orbitRecord)
{
    return orbitRecord->radiusB * zoom + (1.0f - zoom) * orbitRecord->radiusA;
}
