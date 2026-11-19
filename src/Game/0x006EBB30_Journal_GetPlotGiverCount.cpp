struct Stub {
    void* GetAddress_0xC();
};

class Journal {
public:
    char pad0[0x150];
    Stub plotGivers;
    int GetPlotGiverCount();
};

// FUNCTION: 0x006EBB30
int Journal::GetPlotGiverCount() {
    int* p = (int*)plotGivers.GetAddress_0xC();
    if (p[1] == 0) {
        return 0;
    }
    return (p[2] - p[1]) >> 2;
}
