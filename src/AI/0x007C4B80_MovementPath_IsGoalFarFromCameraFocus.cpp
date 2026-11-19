namespace GameModes {
float __cdecl DistanceToFocus2D(void* position);
}

struct MovementParameters {
    int pad0[3];
    int unk0C;
};

__declspec(align(16)) struct AlignedVec4 {
    float x;
    float y;
    float z;
    float w;
};

class MovementPath {
public:
    char pad0[0xc];
    void* world;
    MovementParameters* parameters;
    char pad1[0x30 - 0x14];
    AlignedVec4 goalPosition;
    static bool IsGoalFarFromCameraFocus(void* movementPath);
};

// FUNCTION: 0x007C4B80
bool MovementPath::IsGoalFarFromCameraFocus(void* movementPath)
{
    MovementPath* p = (MovementPath*)movementPath;
    if (p->parameters->unk0C > 2) {
        AlignedVec4 pos;
        pos.x = p->goalPosition.x;
        pos.y = p->goalPosition.y;
        pos.z = p->goalPosition.z;
        float d = GameModes::DistanceToFocus2D(&pos);
        if (d > 29.0) {
            return true;
        }
    }
    return false;
}
