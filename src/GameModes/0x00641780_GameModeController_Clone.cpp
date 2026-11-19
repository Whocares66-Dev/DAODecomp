void* operator_new(unsigned int size);

class GameModeController {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    char pad0[0xd8 - 4];
};

// FUNCTION: 0x00641780
void* GameModeController::Clone()
{
    return new GameModeController(*this);
}
