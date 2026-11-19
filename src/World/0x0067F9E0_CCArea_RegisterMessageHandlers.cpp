// Candidate for 0x0067F9E0 CCArea::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MessageRegistry {
public:
    static void* Get();
};

class CCArea {
public:
    void RegisterHandler_OnMinimapScaleChangedMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0067F9E0
void CCArea::RegisterMessageHandlers()
{
    CCArea* self = (CCArea*)MessageRegistry::Get();
    self->RegisterHandler_OnMinimapScaleChangedMessage();
}
