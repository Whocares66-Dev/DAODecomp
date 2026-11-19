namespace std {
class wstring {
public:
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
};

template<class A, class B>
struct pair {
    pair(const A& a, const B& b);
    ~pair();
    int pad[14];
};

template<class T>
struct vector {
    void push_back(const T& value);
    int pad[4];
};
}

class CCModule {
public:
    char pad0[0x340];
    std::vector<std::pair<std::wstring, std::wstring> > linkedMiniMaps;
    bool ForScript_LinkAreaMiniMaps(const std::wstring& a, const std::wstring& b);
};

// FUNCTION: 0x00602AF0
bool CCModule::ForScript_LinkAreaMiniMaps(const std::wstring& a, const std::wstring& b)
{
    linkedMiniMaps.push_back(std::pair<std::wstring, std::wstring>(a, b));
    return true;
}
