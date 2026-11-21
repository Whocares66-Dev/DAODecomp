#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)


class GameModeLoading {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeLoading();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update();
    virtual void vf24();
    virtual void vf28();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
    virtual unsigned short GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);

    int pad0[0x8c / 4];
    int arrivalPoint[0xA0 / 4];
    GameModeLoadingState* state;

    void FailLoad(int code);
    bool ReadArrivalPoint(void* p);
    void UpdateAreaTransition();
};

// FUNCTION: 0x006C7380
void GameModeLoading::UpdateAreaTransition()
{
    if (state->failCode == 0) {
        if (arrivalPoint[(0xe8 - 0x90) / 4] != 0) {
            if (!ReadArrivalPoint(arrivalPoint)) {
                SetLoadKind(1);
            }
        }
        else {
            FailLoad(0x12);
        }
    }
}
