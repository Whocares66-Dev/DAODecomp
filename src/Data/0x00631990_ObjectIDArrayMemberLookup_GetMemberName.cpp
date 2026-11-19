namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

class String {
public:
    void IntToWide(unsigned int value);
};

class ObjectIDArrayMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};

// FUNCTION: 0x00631990
void* __stdcall ObjectIDArrayMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
