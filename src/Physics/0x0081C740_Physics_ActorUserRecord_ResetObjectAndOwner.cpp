// Candidate for 0x0081C740 Physics::ActorUserRecord::ResetObjectAndOwner. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class ActorUserRecord {
public:
    int objectId;
    int owner;
    void ResetObjectAndOwner();
};
}

// FUNCTION: 0x0081C740
void Physics::ActorUserRecord::ResetObjectAndOwner()
{
    owner = 0;
    objectId = -1;
}
