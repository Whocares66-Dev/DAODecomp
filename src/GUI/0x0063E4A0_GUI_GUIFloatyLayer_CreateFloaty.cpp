namespace GUI {

class StatsFloaty;
class MessageFloaty;
class IconFloaty;
class ActionBarFloaty;
class OffscreenIndicatorFloaty;
class DebugWorldSpaceTextFloaty;

template <class T>
class FloatyPool {
public:
    char pad0[0x48];
    void* AcquireAndConstruct();
};

class GUIFloatyLayer {
public:
    static FloatyPool<StatsFloaty> s_statsFloatyPool;
    static FloatyPool<MessageFloaty> s_messageFloatyPool;
    static FloatyPool<IconFloaty> s_iconFloatyPool;
    static FloatyPool<ActionBarFloaty> s_actionBarFloatyPool;
    static FloatyPool<OffscreenIndicatorFloaty> s_offscreenIndicatorFloatyPool;
    static FloatyPool<DebugWorldSpaceTextFloaty> s_debugWorldSpaceTextFloatyPool;

    void* CreateFloaty(int kind);
};

FloatyPool<StatsFloaty> GUIFloatyLayer::s_statsFloatyPool;
FloatyPool<MessageFloaty> GUIFloatyLayer::s_messageFloatyPool;
FloatyPool<IconFloaty> GUIFloatyLayer::s_iconFloatyPool;
FloatyPool<ActionBarFloaty> GUIFloatyLayer::s_actionBarFloatyPool;
FloatyPool<OffscreenIndicatorFloaty> GUIFloatyLayer::s_offscreenIndicatorFloatyPool;
FloatyPool<DebugWorldSpaceTextFloaty> GUIFloatyLayer::s_debugWorldSpaceTextFloatyPool;

// FUNCTION: 0x0063E4A0
void* GUIFloatyLayer::CreateFloaty(int kind)
{
    void* p;
    switch (kind) {
    case 1:
        p = s_statsFloatyPool.AcquireAndConstruct();
        break;
    case 2:
        p = s_messageFloatyPool.AcquireAndConstruct();
        break;
    case 3:
        p = s_iconFloatyPool.AcquireAndConstruct();
        break;
    case 4:
        p = s_actionBarFloatyPool.AcquireAndConstruct();
        break;
    case 5:
        p = s_offscreenIndicatorFloatyPool.AcquireAndConstruct();
        break;
    case 6:
        p = s_debugWorldSpaceTextFloatyPool.AcquireAndConstruct();
        break;
    default:
        p = 0;
        break;
    }
    if (p != 0) {
        *(int*)((char*)p + 0x28) = kind;
    }
    return p;
}

}
