// Candidate for 0x00718DC0 GameModeGUI::Clone.

class GameMode {
public:
    char pad0[0x98];
};

class GameModeGUI : public GameMode {
public:
    GameModeGUI(const GameModeGUI& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeGUI();
};

// FUNCTION: 0x00718DC0
void* GameModeGUI::Clone()
{
    return new GameModeGUI(*this);
}
