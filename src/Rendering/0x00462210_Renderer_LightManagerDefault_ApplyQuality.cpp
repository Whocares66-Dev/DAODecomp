namespace Renderer {

class LightList {
public:
    int unk0[6];
    static bool ScoreGreater(const void* a, const void* b);
    void SetLimits(int count, bool (*score)(const void*, const void*));
};

class LightManagerDefault {
public:
    char pad0[0xc];
    LightList levelDynamic;
    LightList levelStatic;
    LightList probes;
    LightList ambient;
    LightList figureStatic;
    LightList figureDynamic;
    void ApplyQuality();
};

}

extern int g_graphicsDetailLevel;

// FUNCTION: 0x00462210
void Renderer::LightManagerDefault::ApplyQuality()
{
    int hi = 2;
    int lo = 3;
    if (g_graphicsDetailLevel == 0) {
        hi = 0;
        lo = 1;
    }
    levelDynamic.SetLimits(hi, LightList::ScoreGreater);
    levelStatic.SetLimits(lo, LightList::ScoreGreater);
    figureStatic.SetLimits(lo, LightList::ScoreGreater);
    figureDynamic.SetLimits(hi, LightList::ScoreGreater);
    probes.SetLimits(1, LightList::ScoreGreater);
    ambient.SetLimits(1, LightList::ScoreGreater);
}
