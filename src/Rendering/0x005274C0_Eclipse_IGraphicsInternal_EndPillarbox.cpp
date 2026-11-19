namespace GUI {
class ScaleformManager {
public:
    void UpdateAllLayouts();
};
}

extern GUI::ScaleformManager* g_scaleformManager;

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
};

namespace Eclipse {
class IGraphicsInternal {
public:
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

// FUNCTION: 0x005274C0
void Eclipse::IGraphicsInternal::EndPillarbox()
{
    if (pillarboxOn != 0) {
        if (field58 != 0) {
            if (((Stub*)field58)->GetDword_0xC0() != 0) {
                RectTarget* t = (RectTarget*)((Stub*)field58)->GetDword_0xC0();
                t->SetRect(0, 0, field50, field54);
            }
        }
        if (fieldF0 != 0) {
            fieldF0->flag = 0;
        }
        if (g_scaleformManager != 0) {
            g_scaleformManager->UpdateAllLayouts();
        }
        pillarboxOn = 0;
    }
}
