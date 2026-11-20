// Candidate for 0x009507D0 FUN_009507D0.
float FUN_00915B20(float param_1);

union Slot {
    float f[12];
    unsigned int u[12];
};

struct MouseEntry {
    char padh[0x910];
    unsigned int id;    // +0x910
    int unk4;
    float x;             // +0x918
    float y;             // +0x91c
    char pad[0x30 - 0x10];
};

struct FakeRoot {
    char pad0[0x70];
    float scaleX;
    float scaleY;
    float offX;
    float offY;
    char pad1[0x910 - 0x80];
    unsigned int mid;
    int munk;
    float mx;
    float my;
    char pad2[0x9b8 - 0x920];
    unsigned int count;

    __forceinline void Conv(float& x, float& y)
    {
        x = (FUN_00915B20(x) - offX) / scaleX;
        y = (FUN_00915B20(y) - offY) / scaleY;
    }
    void FUN_009507D0(unsigned int index, float* outX, float* outY, unsigned int* outId);
};

// Converts the pixel position of entry `index` to movie coordinates and returns its id.
// FUNCTION: 0x009507D0
void FakeRoot::FUN_009507D0(unsigned int index, float* outX, float* outY, unsigned int* outId)
{
    if (index < count) {
        float v[2];
        v[0] = (&mx)[index * 12];
        v[1] = (&my)[index * 12];
        Conv(v[0], v[1]);
        float px = v[0], py = v[1];
        if (outX) *outX = px;
        if (outY) *outY = py;
        if (outId) *outId = (&mid)[index * 12];
    }
}
