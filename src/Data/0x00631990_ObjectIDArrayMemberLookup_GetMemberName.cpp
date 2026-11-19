namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_IntToString(unsigned int value);
};

class ObjectIDArrayMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};

// FUNCTION: 0x00631990
void* __stdcall ObjectIDArrayMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
