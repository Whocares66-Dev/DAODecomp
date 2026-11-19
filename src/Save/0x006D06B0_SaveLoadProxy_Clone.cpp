namespace SmartData {
class SmartObject {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad0[0x58 - 0x04];
};
}

class SaveLoadProxy : public SmartData::SmartObject {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();

    char pad1[0x184 - 0x58];
};

// FUNCTION: 0x006D06B0
void* SaveLoadProxy::Clone()
{
    return new SaveLoadProxy(*this);
}
