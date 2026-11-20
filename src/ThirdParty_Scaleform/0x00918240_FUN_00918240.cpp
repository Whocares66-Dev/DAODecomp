// Candidate for 0x00A62FD0 MovementController::GetWaypoint.

class MovementPath {
public:
    void* GetWaypoint(void* out, int index);
};

class MovementController {
public:
    char pad0[0x1c];
    MovementPath* path;
    void* GetWaypoint(void* out, int index);
};

// FUNCTION: 0x00918240
void* MovementController::GetWaypoint(void* out, int index)
{
    path->GetWaypoint(out, index);
    return out;
}
