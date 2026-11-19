// Candidate for 0x0064CA30 GameModePregame::AcceptData.

class AcceptDataSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int Query();
};

class GameModePregame {
public:
    int pad0[0x84 / 4];
    int field84;
    int field88;
    bool AcceptData(void* data);
};

// FUNCTION: 0x0064CA30
bool GameModePregame::AcceptData(void* data)
{
    AcceptDataSource* src = static_cast<AcceptDataSource*>(data);
    int r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    field88 = *(int*)(r + 8);
    field84 = *(int*)(r + 4);
    return true;
}
