#include "GUI/DragonAgeGUISystem.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"

// Stand-in for the callee and the layer object.
class FloatyLayer {
public:
    char pad0[0x18];
    int stageWidth;
    int stageHeight;
    static FloatyLayer* __cdecl Get();
};

// FUNCTION: 0x00606840
bool GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage(const UpdateFloatyLayerStageSizeMessage& message)
{
    FloatyLayer* layer = FloatyLayer::Get();
    if (layer != 0) {
        int h = message.unk8;
        int w = message.unk4;
        layer->stageWidth = w;
        layer->stageHeight = h;
    }
    return true;
}
