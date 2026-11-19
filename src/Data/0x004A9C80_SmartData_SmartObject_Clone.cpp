// Candidate for 0x004A9C80 SmartData::SmartObject::Clone.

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

// FUNCTION: 0x004A9C80
void* SmartData::SmartObject::Clone()
{
    return new SmartObject(*this);
}
