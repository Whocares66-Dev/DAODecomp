namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
};
}

class PlaySoundSetEntryMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int soundSetId;
};

// FUNCTION: 0x0060ADF0
void* PlaySoundSetEntryMessage::GetName()
{
    static unsigned int s_guard;
    static std::wstring s_name(L"PlaySoundSetEntryMessage");
    return &s_name;
}
