// Candidate for 0x00693950 TutorialControl::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MessageRegistry {
public:
    static void* Get();
};

class TutorialControl {
public:
    void RegisterHandler_ConsumeTutorialMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00693950
void TutorialControl::RegisterMessageHandlers()
{
    TutorialControl* self = (TutorialControl*)MessageRegistry::Get();
    self->RegisterHandler_ConsumeTutorialMessage();
}
