// Candidate for 0x00517BF0 GUI::ScaleformManager::GetClassInfo. Check: python tools/daocheck.py <this file>

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
}

namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
};
}

extern int DAT_00C3139C;
extern int DAT_00BF64F0;
extern int DAT_00BF64EC;
extern int DAT_00BF0440;

// FUNCTION: 0x00517BF0
void* GUI::ScaleformManager::GetClassInfo() {
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C = DAT_00C3139C | 1;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    return &DAT_00BF64EC;
}
