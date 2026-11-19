// Candidate for 0x005C5F40 SmartData::NullAttribute::GetTextInto.

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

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
};

class NullAttribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~NullAttribute();
    virtual bool HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* outText);
    virtual double GetNumber();
    virtual void* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    unsigned int unk1C;
};
}

// FUNCTION: 0x005C5F40
void* SmartData::NullAttribute::GetTextInto(void* outText)
{
    void* p;
    if (this->unk1C >= 8)
        p = (void*)this->unk8;
    else
        p = &this->unk8;
    ECBase::ECString::Format(outText, (unsigned short*)L"NULL (%ls)", p);
    return outText;
}
