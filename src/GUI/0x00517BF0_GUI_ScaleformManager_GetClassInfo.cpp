// Candidate for 0x00517BF0 GUI::ScaleformManager::GetClassInfo. Check: python tools/daocheck.py <this file>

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
extern Messages::ClassInfo DAT_00BF64EC;
extern int DAT_00BF0440;

// FUNCTION: 0x00517BF0
Messages::ClassInfo* GUI::ScaleformManager::GetClassInfo() {
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C = DAT_00C3139C | 1;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    return &DAT_00BF64EC;
}
