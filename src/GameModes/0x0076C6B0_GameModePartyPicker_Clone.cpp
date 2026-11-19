class GameModePartyPicker {
public:
    GameModePartyPicker(const GameModePartyPicker& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterMessageHandlers();
    virtual ~GameModePartyPicker();

    char pad0[0x1b0 - 0x04];
};

// FUNCTION: 0x0076C6B0
void* GameModePartyPicker::Clone()
{
    return new GameModePartyPicker(*this);
}
