namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int buf[4];
    unsigned int size;
    unsigned int capacity;
};
}

void FUN_00AD76C0();
int __cdecl atexit(void (__cdecl *func)(void));

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class ShowItemExamineMessage : public Messages::Message {
public:
    ShowItemExamineMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~ShowItemExamineMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    std::wstring name;
    int unk1C;
    bool flag20;
    bool flag21;
};

// FUNCTION: 0x0071FFA0
void* ShowItemExamineMessage::GetName()
{
    static std::wstring s_name(L"ShowItemExamineMessage");
    return &s_name;
}
