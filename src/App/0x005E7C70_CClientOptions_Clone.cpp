// Candidate for 0x005E7C70 CClientOptions::Clone.

namespace SmartData {
class SmartObject {
public:
    SmartObject(const SmartObject& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
    char pad0[0x58 - 0x04];
};
}

class CClientOptions : public SmartData::SmartObject {
public:
    CClientOptions(const CClientOptions& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientOptions();
    char pad1[0x940 - 0x58];
};

// FUNCTION: 0x005E7C70
void* CClientOptions::Clone()
{
    return new CClientOptions(*this);
}
