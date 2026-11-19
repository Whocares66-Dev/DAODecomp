namespace SmartData {
class SmartObject {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad0[0xb8 - 0x04];
};
}

class ArmyControl : public SmartData::SmartObject {
public:
    ArmyControl(const ArmyControl& other);
    virtual void * GetClassInfo();
    virtual void * Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ArmyControl();
};

// FUNCTION: 0x006FDF60
void* ArmyControl::Clone()
{
    return new ArmyControl(*this);
}
