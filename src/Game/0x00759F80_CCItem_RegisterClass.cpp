// Candidate for 0x00759F80 CCItem::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class CCItem : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00759F80
void CCItem::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
