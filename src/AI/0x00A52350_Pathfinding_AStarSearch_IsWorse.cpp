namespace Pathfinding {
class AStarSearch {
public:
    static bool __stdcall IsWorse(float* a, float* b);
};
}

// FUNCTION: 0x00A52350
bool __stdcall Pathfinding::AStarSearch::IsWorse(float* a, float* b)
{
    double hi = *b + 0.0010000000474974513;
    if (*a > hi) {
        return true;
    }
    if (*a > *b - 0.0010000000474974513) {
        if (*a < hi) {
            return a[1] < b[1] - 0.0010000000474974513;
        }
    }
    return false;
}
