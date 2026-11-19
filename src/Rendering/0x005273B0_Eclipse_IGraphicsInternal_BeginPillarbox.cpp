namespace GUI {
class ScaleformManager {
public:
    void UpdateAllLayouts();
};
}

extern GUI::ScaleformManager* g_scaleformManager;
extern double g_aspectRatioSixteenByNine;

class Stub {
public:
    void* GetDword_0xC0();
};

class RectTarget {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void SetRect(int a, int b, int c, int d);
};

class Flagged {
public:
    char pad0[0x24];
    unsigned char flag;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
};

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void BeginPillarbox();
    virtual void EndPillarbox();
    char pad0[0x14 - 4];
    unsigned char pillarboxOn;
    char pad1[0x50 - 0x15];
    int field50;
    int field54;
    void* field58;
    char pad2[0xF0 - 0x5C];
    Flagged* fieldF0;
};
}

// FUNCTION: 0x005273B0
void Eclipse::IGraphicsInternal::BeginPillarbox()
{
    if (field58 != 0 && ((Stub*)field58)->GetDword_0xC0() != 0) {
        unsigned height = field54;
        if (height > 0) {
            unsigned w = field50;
            float h = (float)height;
            float r = (float)w / h;
            if (r > g_aspectRatioSixteenByNine) {
                pillarboxOn = 1;
                int width = (int)(h * 16.0 / 9.0);
                int x = (int)(w >> 1) - width / 2;
                RectTarget* t = (RectTarget*)((Stub*)field58)->GetDword_0xC0();
                t->SetRect(x, 0, width, height);
                if (fieldF0 != 0) {
                    fieldF0->flag = 1;
                    fieldF0->unk28 = x;
                    fieldF0->unk2C = 0;
                    fieldF0->unk30 = width;
                    fieldF0->unk34 = height;
                }
                if (g_scaleformManager != 0) {
                    g_scaleformManager->UpdateAllLayouts();
                }
            }
        }
    }
}
