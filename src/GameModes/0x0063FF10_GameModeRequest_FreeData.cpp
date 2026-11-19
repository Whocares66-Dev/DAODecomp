// Candidate for 0x0063FF10 GameModeRequest::FreeData.

class GameModeData {
public:
    virtual void Slot0();
    virtual void Slot1(int flags);
};

class GameModeRequest {
public:
    int unk0[3];
    GameModeData* data;

    void FreeData();
};

// FUNCTION: 0x0063FF10
void GameModeRequest::FreeData()
{
    if (data) {
        data->Slot0();
        if (data) {
            data->Slot1(1);
            data = 0;
        }
    }
}
