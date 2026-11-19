namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
};
}

class FocusCameraOnObject : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0062F180
void* FocusCameraOnObject::GetName()
{
    static std::wstring s_name(L"FocusCameraOnObject");
    return &s_name;
}
