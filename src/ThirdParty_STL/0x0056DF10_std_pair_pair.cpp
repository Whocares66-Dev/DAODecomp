namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template<class T> struct vector { int pad[6]; ~vector(); };
template<class A, class B> struct pair;
}

namespace Math { struct Vector4f { float x, y, z, w; }; }
template<class T> struct StringMap {
    char pad[0x1c];
    ~StringMap();
};

namespace std {
template<> struct pair<wstring, StringMap<vector<Math::Vector4f>>> {
    wstring first;
    StringMap<vector<Math::Vector4f>> second;
    ~pair();
};
}

// FUNCTION: 0x0056DF10
std::pair<std::wstring,StringMap<std::vector<Math::Vector4f>>>::~pair() {}
