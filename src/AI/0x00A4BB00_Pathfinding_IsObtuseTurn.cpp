class Pathfinding {
public:
    static int __stdcall IsObtuseTurn(float* a, float* b, float* c);
};

// FUNCTION: 0x00A4BB00
int __stdcall Pathfinding::IsObtuseTurn(float* a, float* b, float* c)
{
    float* pc = c;
    float d = (a[1] - b[1]) * (a[1] - b[1]) + (a[0] - b[0]) * (a[0] - b[0]);
    float s = (pc[1] - b[1]) * (pc[1] - b[1]) + (pc[0] - b[0]) * (pc[0] - b[0]);
    float r = (a[0] - pc[0]) * (a[0] - pc[0]) + (a[1] - pc[1]) * (a[1] - pc[1]);
    if (s + d < r) {
        return 1;
    }
    return 0;
}
