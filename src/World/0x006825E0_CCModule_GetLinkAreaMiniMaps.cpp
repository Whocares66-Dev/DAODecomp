namespace std {
template<class A, class B> struct pair { A first; B second; };
struct wstring { };
template<class T> struct vector {
    vector();
    vector(const vector& other);
};
}

class CCModule {
public:
    char pad0[0x340];
    std::vector<std::pair<std::wstring, std::wstring> > linkedMiniMaps;
    std::vector<std::pair<std::wstring, std::wstring> > GetLinkAreaMiniMaps();
};

// FUNCTION: 0x006825E0
std::vector<std::pair<std::wstring, std::wstring> > CCModule::GetLinkAreaMiniMaps()
{
    volatile int state = 0;
    return linkedMiniMaps;
}
