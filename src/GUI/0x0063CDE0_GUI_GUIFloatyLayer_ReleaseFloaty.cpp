namespace GUI {

class StatsFloaty;
class MessageFloaty;
class IconFloaty;
class ActionBarFloaty;
class OffscreenIndicatorFloaty;
class DebugWorldSpaceTextFloaty;

template<class T> class FloatyPool {
public:
    void Release(void* floatyRef);
};

class Floaty {
public:
    virtual void vf00();
    virtual void vf04(int a, int b, int c);
    void QueueDestroy();
    char pad4[0x1c];
    unsigned char unk20;
    unsigned char pad21[7];
    int unk28;
};

class GUIFloatyLayer {
public:
    static FloatyPool<StatsFloaty> s_statsFloatyPool;
    static FloatyPool<MessageFloaty> s_messageFloatyPool;
    static FloatyPool<IconFloaty> s_iconFloatyPool;
    static FloatyPool<ActionBarFloaty> s_actionBarFloatyPool;
    static FloatyPool<OffscreenIndicatorFloaty> s_offscreenIndicatorFloatyPool;
    static FloatyPool<DebugWorldSpaceTextFloaty> s_debugWorldSpaceTextFloatyPool;
    void ReleaseFloaty(void* floatyRef);
};

}

// FUNCTION: 0x0063CDE0
void GUI::GUIFloatyLayer::ReleaseFloaty(void* floatyRef)
{
    Floaty* f = *(Floaty**)floatyRef;
    if (f != 0) {
        f->QueueDestroy();
        (*(Floaty**)floatyRef)->vf04(0, 0, 0);
        Floaty* g = *(Floaty**)floatyRef;
        int kind = g->unk28;
        g->unk28 = 0;
        (*(Floaty**)floatyRef)->unk20 = 1;
        switch (kind) {
        case 1:
            s_statsFloatyPool.Release(floatyRef);
            return;
        case 2:
            s_messageFloatyPool.Release(floatyRef);
            return;
        case 3:
            s_iconFloatyPool.Release(floatyRef);
            return;
        case 4:
            s_actionBarFloatyPool.Release(floatyRef);
            return;
        case 5:
            s_offscreenIndicatorFloatyPool.Release(floatyRef);
            return;
        case 6:
            s_debugWorldSpaceTextFloatyPool.Release(floatyRef);
            return;
        }
    }
}
