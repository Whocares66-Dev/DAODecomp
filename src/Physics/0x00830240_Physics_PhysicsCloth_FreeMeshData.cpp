// Candidate for 0x00830240 Physics::PhysicsCloth::FreeMeshData. Check: python tools/daocheck.py <this file>

namespace ECMemory {
void operator_delete(void* p);
}

namespace Physics {

struct MeshFootprint {
    void* p0;
    int u4;
    int u8;
    int u0C;
    int u10;
    void* p14;
    void* p18;
    int u1C;
    int u20;
    void* p24;
    void* p28;
    int u2C;
    int u30;
    void* p34;
};

class PhysicsCloth {
public:
    void FreeMeshData();

    int unk0;
    int unk4;
    MeshFootprint* footprint;
};
}

// FUNCTION: 0x00830240
void Physics::PhysicsCloth::FreeMeshData()
{
    if (footprint != 0) {
        ECMemory::operator_delete(footprint->p0);
        ECMemory::operator_delete(footprint->p14);
        ECMemory::operator_delete(footprint->p18);
        ECMemory::operator_delete(footprint->p24);
        ECMemory::operator_delete(footprint->p28);
        ECMemory::operator_delete(footprint->p34);
        ECMemory::operator_delete(footprint);
        footprint = 0;
    }
}
