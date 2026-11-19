// Candidate for 0x0064DB30 GameModePregame::RegisterMessageHandlers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MessageRegistry {
public:
    static void* Get();
};

class GameModePregame {
public:
    void RegisterHandler_RefreshCreditEntriesMessage();
    void RegisterHandler_ShowCreditsMessage();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0064DB30
void GameModePregame::RegisterMessageHandlers()
{
    GameModePregame* self = (GameModePregame*)MessageRegistry::Get();
    self->RegisterHandler_RefreshCreditEntriesMessage();
    self = (GameModePregame*)MessageRegistry::Get();
    self->RegisterHandler_ShowCreditsMessage();
}
