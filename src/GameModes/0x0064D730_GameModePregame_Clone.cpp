// Candidate for 0x0064D730 GameModePregame::Clone. Check: python tools/daocheck.py <this file>

class GameModePregame {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    static ClassNode s_classInfo;
    GameModePregame(const GameModePregame& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual ~GameModePregame();
    char pad0[0xc8 - 0x04];
};

// FUNCTION: 0x0064D730
void* GameModePregame::Clone()
{
    return new GameModePregame(*this);
}
