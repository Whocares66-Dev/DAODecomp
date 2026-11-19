namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class ScriptBackend {
public:
    void ForScript_IntToString(unsigned int value);
};

extern "C" int __cdecl atexit(void (__cdecl* func)(void));

namespace SmartData {
template<class T>
class ExplicitObjectIDMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, T index);
};
}

// FUNCTION: 0x005D6400
template<>
void* __stdcall SmartData::ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
