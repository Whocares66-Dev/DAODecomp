// Candidate for 0x00402A90 Messages::MessageObserver::RegisterClass.

namespace Messages {

struct ClassInfo {
    void* unk0;
    void* parent;
};

class MessageReceiver {
public:
    static ClassInfo s_classInfo;
};

class MessageObserver {
public:
    static ClassInfo s_classInfo;
    void* RegisterClass();
};

}

extern unsigned int DAT_00C1D1B4;

// FUNCTION: 0x00402A90
void* Messages::MessageObserver::RegisterClass()
{
    unsigned int flag = 1;
    if ((DAT_00C1D1B4 & flag) == 0) {
        DAT_00C1D1B4 = DAT_00C1D1B4 | flag;
        s_classInfo.parent = &MessageReceiver::s_classInfo;
    }
    return (void*)1;
}
