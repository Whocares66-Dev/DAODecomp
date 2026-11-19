// Candidate for 0x0070E7B0 GameModeExplore::Clone.

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    char pad0[0x84 - 0x04];
};

// keeps its own GameModeExplore: DIFFERS 0x0070e7b0 GameModeExplore::Clone  (34 bytes, original 109)
class GameModeExplore : public GameMode {
public:
    GameModeExplore(const GameModeExplore& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GameModeExplore();

    char pad0[0x700 - 0x84];
};

// FUNCTION: 0x0070E7B0
void* GameModeExplore::Clone()
{
    return new GameModeExplore(*this);
}
