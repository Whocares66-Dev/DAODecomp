namespace std {
template<class T>
struct vector {
    void resize(unsigned int n);
};
}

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
