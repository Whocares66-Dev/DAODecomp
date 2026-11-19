// Candidate for 0x006927B0 GameModeCutscene::Clone.

void* operator_new(unsigned int size);

class GameModeCutscene {
public:
    GameModeCutscene(const GameModeCutscene& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCutscene();
    virtual bool AcceptData(void* data);
    char pad0[0xd8 - 4];
};

// FUNCTION: 0x006927B0
void* GameModeCutscene::Clone()
{
    return new GameModeCutscene(*this);
}
