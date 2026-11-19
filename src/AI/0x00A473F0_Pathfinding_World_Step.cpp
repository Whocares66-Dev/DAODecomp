namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool freeStorage);
    char pad[0x10];
};
}

namespace Pathfinding {

class PathSub24 {
public:
    void FUN_005198D0(bool b);
    char pad[0x20];
};

class PathData {
public:
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    int unk10;
    ECBase::ECDynArray<int> unk14;
    PathSub24 sub24;
};

class PathState {
public:
    char pad0[0x74];
    int unk74;
    int unk78;
    char pad7C[4];
    PathData* data;
};

class World {
public:
    int StepPath(void* start, void* goal, unsigned int params, void** pathPtr, float timeLimit);
    int Step(void* start, void* goal, unsigned int params, void** pathPtr, float timeLimit);
};

}

// FUNCTION: 0x00A473F0
int Pathfinding::World::Step(void* start, void* goal, unsigned int params, void** pathPtr, float timeLimit)
{
    int iVar3 = 8;
    if (*pathPtr != 0 && ((Pathfinding::PathState*)*pathPtr)->data != 0) {
        Pathfinding::PathData* d = ((Pathfinding::PathState*)*pathPtr)->data;
        if (((Pathfinding::PathState*)*pathPtr)->unk74 == 0 ||
            (((Pathfinding::PathState*)*pathPtr)->unk78 - ((Pathfinding::PathState*)*pathPtr)->unk74) / 12 == 0) {
            d->unk10 = 0;
            ((Pathfinding::PathState*)*pathPtr)->data->unkC = 0.0f;
            ((Pathfinding::PathState*)*pathPtr)->data->unk14.Clear(false);
            ((Pathfinding::PathState*)*pathPtr)->data->sub24.FUN_005198D0(false);
            d->unk0 = 0;
        }
        iVar3 = StepPath(start, goal, params, pathPtr, timeLimit);
    }
    return iVar3;
}
