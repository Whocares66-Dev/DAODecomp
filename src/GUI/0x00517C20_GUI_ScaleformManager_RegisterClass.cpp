namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void* RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
}

namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void* RegisterMessageHandlers();
    virtual ~ScaleformManager();
};
}

extern int DAT_00C3139C;
extern int DAT_00BF64F0;
extern int DAT_00BF64EC;
extern int DAT_00BF0440;

// FUNCTION: 0x00517C20
void* GUI::ScaleformManager::RegisterClass() {
    int r = 1;
    if ((DAT_00C3139C & r) == 0) {
        DAT_00C3139C = DAT_00C3139C | r;
        DAT_00BF64F0 = (int)&DAT_00BF0440;
    }
    if (DAT_00BF64EC == -1) {
        return GUI::ScaleformManager::RegisterMessageHandlers();
    }
    return (void*)r;
}
