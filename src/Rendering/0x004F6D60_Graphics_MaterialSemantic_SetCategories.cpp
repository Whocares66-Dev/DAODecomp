namespace std {
struct wstring {
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    unsigned int size;
    unsigned int res;
    bool empty() const { return size == 0; }
    const wchar_t* c_str() const { return res >= 8 ? bx.ptr : bx.buf; }
};
}

namespace Graphics {

unsigned long long ParseMaterialCategories(const wchar_t* text);

class MaterialSemantic {
public:
    void SetCategories(const std::wstring& list);
    int pad0[12];
    unsigned long long categories;
};

}

// FUNCTION: 0x004F6D60
void Graphics::MaterialSemantic::SetCategories(const std::wstring& list)
{
    if (!list.empty())
        categories = ParseMaterialCategories(list.c_str());
}
