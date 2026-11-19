// Stand-ins for the callee and the layer object.
class FloatyLayer {
public:
    char pad0[0x18];
    int stageWidth;
    int stageHeight;
    static FloatyLayer* __cdecl Get();
};

namespace GUI {
    class DragonAgeGUISystem {
    public:
        static bool __stdcall HandleMessage_UpdateFloatyLayerStageSizeMessage(void* message);
    };
}

struct FloatyStageSizeMessage {
    int unk0;
    int width;
    int height;
};

// FUNCTION: 0x00606840
bool __stdcall GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage(void* message)
{
    FloatyLayer* layer = FloatyLayer::Get();
    if (layer != 0) {
        FloatyStageSizeMessage* m = (FloatyStageSizeMessage*)message;
        int h = m->height;
        int w = m->width;
        layer->stageWidth = w;
        layer->stageHeight = h;
    }
    return true;
}
