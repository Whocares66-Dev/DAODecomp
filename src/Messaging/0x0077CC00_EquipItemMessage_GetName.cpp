namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

class EquipItemMessage {
public:
    void* GetName();
};

// FUNCTION: 0x0077CC00
void* EquipItemMessage::GetName()
{
    static std::wstring s_name(L"EquipItemMessage");
    return &s_name;
}
