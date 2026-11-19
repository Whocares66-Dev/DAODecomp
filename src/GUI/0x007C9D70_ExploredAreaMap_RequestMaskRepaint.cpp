void* __cdecl GetFullMapScene();

class ExploredAreaMap;

class MinimapRefreshOperation {
public:
    int unk0;
    unsigned char pending;
    unsigned char unk5;
    unsigned short unk6;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    void* guiMap;
    int unk24;
    int unk28;
    int unk2C;
    float brushScale;
    ExploredAreaMap* exploredMap;
};

class ExploredAreaMap {
public:
    float left;
    float bottom;
    float right;
    float top;
    int unk10;
    int unk14;
    int width;
    int height;
    int lastCellX;
    int pad0[2];
    MinimapRefreshOperation* refreshOperation;
    void RequestMaskRepaint();
    static ExploredAreaMap* s_current;
    static float s_exploreRadius;
};

// FUNCTION: 0x007C9D70
void ExploredAreaMap::RequestMaskRepaint()
{
    if (s_current == this) {
        void* scene = GetFullMapScene();
        if (scene != 0) {
            float brush = (float)((s_exploreRadius / (right - left)) * 2.0 * 2.0 * 1.25);
            refreshOperation->guiMap = scene;
            refreshOperation->exploredMap = this;
            refreshOperation->brushScale = brush;
            refreshOperation->pending = 1;
        }
    }
}
