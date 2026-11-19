class ECMemory {
public:
    static void Statistics(unsigned int* a, unsigned int* b, int c, int d);
};

namespace Physics {
class PhysicsManager {
public:
    void GetMemoryFootprint(unsigned int* amount, unsigned int* second);
};
}

// FUNCTION: 0x00818720
void Physics::PhysicsManager::GetMemoryFootprint(unsigned int* amount, unsigned int* second)
{
    *amount = 0;
    *second = 0;
    unsigned int a = 0;
    unsigned int b = 0;
    ECMemory::Statistics(&a, &b, 0, 7);
    float f = (float)a;
    int r = (int)(f * 0.8f);
    *amount = r;
}
