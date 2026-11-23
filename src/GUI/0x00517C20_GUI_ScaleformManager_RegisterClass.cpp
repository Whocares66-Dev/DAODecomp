#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
};
}

extern int DAT_00C3139C;
extern int DAT_00BF64F0;
extern int DAT_00BF64EC;
extern int DAT_00BF0440;

// FUNCTION: 0x00517C20
int GUI::ScaleformManager::RegisterClass() {
    int r = 1;
    if ((DAT_00C3139C & r) == 0) {
        DAT_00C3139C = DAT_00C3139C | r;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    if (DAT_00BF64EC == -1) {
        GUI::ScaleformManager::RegisterMessageHandlers();
    }
    else { return r; }
}


