namespace GUI {
class ScaleformManager {
public:
    void UpdateAllLayouts();
};
}

extern GUI::ScaleformManager* g_scaleformManager;

#include "Stub.h"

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

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x005274C0
void Eclipse::IGraphicsInternal::EndPillarbox()
{
    if (pillarboxOn != 0) {
        if (scene58 != 0) {
            if (((Stub*)scene58)->GetDword_0xC0() != 0) {
                RectTarget* t = (RectTarget*)((Stub*)scene58)->GetDword_0xC0();
                t->SetRect(0, 0, field50, field54);
            }
        }
        if (fieldF0 != 0) {
            ((Flagged*)fieldF0)->flag = 0;
        }
        if (g_scaleformManager != 0) {
            g_scaleformManager->UpdateAllLayouts();
        }
        pillarboxOn = 0;
    }
}
