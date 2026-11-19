namespace std {
class wstring;
template<class T> class vector {
public:
    vector(unsigned int count = 0);
    ~vector();
    int pad[4];
};
template<> class vector<void*> {
public:
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    CharGenMorphConfig();
    ~CharGenMorphConfig();
private:
    std::vector<void*> ptrs0;
    std::vector<std::wstring> list10[6];
    std::vector<std::wstring> list70[6];
    std::vector<void*> listD0[6];
    std::vector<std::wstring> list130[6];
    std::vector<std::wstring> v190;
    std::vector<std::wstring> v1A0;
    std::vector<std::wstring> v1B0;
    std::vector<std::wstring> v1C0;
    std::vector<std::wstring> v1D0;
    std::vector<std::wstring> v1E0;
    std::vector<std::wstring> v1F0;
    std::vector<std::wstring> v200;
    std::vector<std::wstring> v210;
    std::vector<std::wstring> v220;
    std::vector<std::wstring> v230;
};
}

// FUNCTION: 0x00802CD0
GUI::CharGenMorphConfig::CharGenMorphConfig()
{
}
