// Candidate for 0x0070AAD0 GameModeExplore::HandleMessage_ShowAllFloatiesMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class FloatyLayer {
public:
    static FloatyLayer* Get();
    int pad0[5];
    unsigned char pad14;
    unsigned char unk15;
};

class GameModeExplore {
public:
    bool HandleMessage_ShowAllFloatiesMessage(void* message);
};

// FUNCTION: 0x0070AAD0
bool GameModeExplore::HandleMessage_ShowAllFloatiesMessage(void* message)
{
    FloatyLayer* layer = FloatyLayer::Get();
    layer->unk15 = 0;
    return true;
}
