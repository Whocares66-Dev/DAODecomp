// Candidate for 0x00725E00 CraftItemMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class CraftItemMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int recipeId;
    unsigned int objectId;
};

// FUNCTION: 0x00725E00
void* CraftItemMessage::GetName()
{
    static std::wstring s_name(L"CraftItemMessage");
    return &s_name;
}
