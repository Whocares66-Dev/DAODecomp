// Candidate for 0x005DE180 CClientOptions::HandleMessage_SetClientOptionMessage.

namespace std {
class wstring {
public:
    wchar_t* ptr;
    unsigned int size;
    unsigned int capacity;
    wchar_t buf[8];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int find(wchar_t c, unsigned int pos) const;
    wstring substr(unsigned int pos, unsigned int count) const;
};
}

class IAttribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual unsigned int GetMemberId(std::wstring* name);
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void SetValue(void* value);
};

class Stub {
public:
    IAttribute* CallVirtualSlot0(unsigned int id);
};

struct SetClientOptionMessage {
    int unk0;
    std::wstring name;  // +4
};

class CClientOptions {
public:
    void ApplyAudioOptions();
    bool HandleMessage_SetClientOptionMessage(SetClientOptionMessage* msg);
};

// FUNCTION: 0x005DE180
bool CClientOptions::HandleMessage_SetClientOptionMessage(SetClientOptionMessage* msg)
{
    std::wstring* name = &msg->name;
    int dot = name->find(L'.', 0);
    if (dot >= 0) {
        std::wstring prefix = name->substr(0, dot);
        std::wstring rest = name->substr(dot + 1, 0xffffffff);
        unsigned int id = ((IAttribute*)((char*)this + 0x1c))->GetMemberId(&prefix);
        IAttribute* sub = ((Stub*)((char*)this + 0x1c))->CallVirtualSlot0(id);
        unsigned int id2 = sub->GetMemberId(&rest);
        IAttribute* sub2 = ((Stub*)sub)->CallVirtualSlot0(id2);
        sub2->SetValue((char*)msg + 0x20);
    } else {
        unsigned int id = ((IAttribute*)((char*)this + 0x1c))->GetMemberId(name);
        IAttribute* sub = ((Stub*)((char*)this + 0x1c))->CallVirtualSlot0(id);
        sub->SetValue((char*)msg + 0x20);
    }
    ApplyAudioOptions();
    return true;
}
