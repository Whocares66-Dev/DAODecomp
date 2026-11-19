class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual bool HasMember(unsigned int id) = 0;
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name) = 0;
    virtual void GetMemberName() = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual void* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void vf54(void* p);
};
}

// FUNCTION: 0x006CD820
bool SmartData::IAttribute::SetFromAttribute(void* other)
{
    SmartData::IAttribute* o = (SmartData::IAttribute*)other;
    void* a = o->GetTypeTag();
    void* b = this->GetTypeTag();
    if (b == a) {
        void** vt = *(void***)this;
        void* p = ((Stub*)other)->GetAddress_0xC();
        ((void (__thiscall*)(void*, void*))vt[21])(this, p);
        return true;
    }
    return false;
}
