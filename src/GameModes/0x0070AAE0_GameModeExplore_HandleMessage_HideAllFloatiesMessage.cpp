// Candidate for 0x0070AAE0 GameModeExplore::HandleMessage_HideAllFloatiesMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class FloatyLayer {
public:
    static FloatyLayer* Get();
    int pad0[5];
    char pad14;
    unsigned char unk15;
};

#include <GameModeExplore.h>

// FUNCTION: 0x0070AAE0
bool GameModeExplore::HandleMessage_HideAllFloatiesMessage(const ::HideAllFloatiesMessage& messageRef)
{
    void* message = (void*)&messageRef;
    FloatyLayer* layer = FloatyLayer::Get();
    layer->unk15 = 1;
    return true;
}
