namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
};
}

class Journal : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Journal();
};

// FUNCTION: 0x006F6110
void Journal::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        Journal::RegisterMessageHandlers();
    }
}
