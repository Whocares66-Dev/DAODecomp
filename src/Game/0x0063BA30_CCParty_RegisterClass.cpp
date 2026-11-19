namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class CCParty : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0063BA30
void CCParty::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
