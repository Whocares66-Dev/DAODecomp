// Candidate for 0x0081C470 Physics::ActorUserRecord::ActorUserRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class ActorUserRecord {
public:
    int objectId;
    int owner;
    int unk8;
    int unkC;
    ActorUserRecord();
};
}

// FUNCTION: 0x0081C470
Physics::ActorUserRecord::ActorUserRecord()
{
    objectId = -1;
    owner = 0;
    unkC = 0;
    unk8 = -1;
}
