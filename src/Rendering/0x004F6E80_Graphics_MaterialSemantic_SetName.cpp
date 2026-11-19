namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialSemantic {
public:
    void SetName(const std::wstring& name);
    static int NameToId(const std::wstring& name);
    int pad0;
    std::wstring name;
    int pad1[(0x3c - 0x4 - sizeof(std::wstring)) / 4];
    int id;
};
}

// FUNCTION: 0x004F6E80
void Graphics::MaterialSemantic::SetName(const std::wstring& n)
{
    name = n;
    id = NameToId(name);
}
