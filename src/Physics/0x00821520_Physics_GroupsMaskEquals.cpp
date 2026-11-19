class Physics {
public:
    static bool __stdcall GroupsMaskEquals(void* a, void* b);
};

// FUNCTION: 0x00821520
bool __stdcall Physics::GroupsMaskEquals(void* a, void* b)
{
    int* pa = (int*)a;
    int* pb = (int*)b;
    if (pa[0] == pb[0] && pa[1] == pb[1] && pa[2] == pb[2] && pa[3] == pb[3]) {
        return true;
    }
    return false;
}
