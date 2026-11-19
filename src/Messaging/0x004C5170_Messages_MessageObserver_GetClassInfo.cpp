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
    static ClassInfo* GetClassInfo();
};

}

extern unsigned int DAT_00C1D1B4;

// FUNCTION: 0x004C5170
Messages::ClassInfo* Messages::MessageObserver::GetClassInfo()
{
    unsigned int flag = 1;
    if ((DAT_00C1D1B4 & flag) == 0) {
        DAT_00C1D1B4 = DAT_00C1D1B4 | flag;
        s_classInfo.parent = &MessageReceiver::s_classInfo;
    }
    return &s_classInfo;
}
