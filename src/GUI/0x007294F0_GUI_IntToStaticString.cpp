// Candidate for 0x007294F0 GUI::IntToStaticString.

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_IntToString(int value);
};

// FUNCTION: 0x007294F0
namespace GUI {
void* __stdcall IntToStaticString(int unused, int value)
{
    static std::wstring s_buffer;
    ((ScriptBackend*)&s_buffer)->ForScript_IntToString(value);
    return &s_buffer;
}
}
