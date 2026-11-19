// Candidate for 0x0081C120 Physics::RigidBodyPrototype::AddJoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Physics {
class RigidBodyPrototype {
public:
    int pad0[0x14 / 4];
    std::vector<unsigned int> joints;
    void AddJoint(unsigned int joint);
};
}

// FUNCTION: 0x0081C120
void Physics::RigidBodyPrototype::AddJoint(unsigned int joint)
{
    joints.push_back(joint);
}
