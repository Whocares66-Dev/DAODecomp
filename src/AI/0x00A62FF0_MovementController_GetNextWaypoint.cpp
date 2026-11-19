class MovementPath;

namespace MovementPath_decl {}

class MovementPath {
public:
    int NextWaypoint();
    void* GetWaypoint(void* out, int index);
};

class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    void* GetNextWaypoint(void* out);
};

// FUNCTION: 0x00A62FF0
void* MovementController::GetNextWaypoint(void* out)
{
    int index = path->NextWaypoint();
    path->GetWaypoint(out, index);
    return out;
}
