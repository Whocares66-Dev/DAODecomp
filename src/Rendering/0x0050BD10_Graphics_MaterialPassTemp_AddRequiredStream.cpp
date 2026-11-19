// Candidate for 0x0050BD10 Graphics::MaterialPassTemp::AddRequiredStream. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
struct wstring {
};
}

namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[0x2D];                              // 0x00..0xB3
    std::vector<std::wstring> requiredStreams;   // 0xB4
    void AddRequiredStream(const std::wstring& name);
};
}

// FUNCTION: 0x0050BD10
void Graphics::MaterialPassTemp::AddRequiredStream(const std::wstring& name)
{
    requiredStreams.push_back(name);
}
