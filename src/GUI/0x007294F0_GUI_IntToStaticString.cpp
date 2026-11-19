namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class String {
public:
    void IntToWide(int value);
};

// FUNCTION: 0x007294F0
namespace GUI {
void* __stdcall IntToStaticString(int unused, int value)
{
    static std::wstring s_buffer;
    ((String*)&s_buffer)->IntToWide(value);
    return &s_buffer;
}
}
