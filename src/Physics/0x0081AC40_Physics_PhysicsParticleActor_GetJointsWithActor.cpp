#include <vector>
// out of line in the exe (0x0063D330)
template<> void std::vector<unsigned int>::resize(size_type _Newsize);

namespace Physics {
class PhysicsParticleActor {
public:
    void GetJointsWithActor(void* otherActor, std::vector<unsigned int>& outVector);
};
}

// FUNCTION: 0x0081AC40
void Physics::PhysicsParticleActor::GetJointsWithActor(void* otherActor, std::vector<unsigned int>& outVector)
{
    outVector.resize(0);
}
