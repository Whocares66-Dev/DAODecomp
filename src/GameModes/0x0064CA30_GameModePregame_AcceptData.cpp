// Candidate for 0x0064CA30 GameModePregame::AcceptData.

#include "GameModePregame.h"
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
