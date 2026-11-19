namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Graphics {
class MaterialTextureDeclaration {
public:
    unsigned int parameterNameId;
    std::wstring prefix;
    std::wstring suffix;
    unsigned int defaultNameId;

    MaterialTextureDeclaration(const MaterialTextureDeclaration& source);
};
}

// FUNCTION: 0x004FEA00
Graphics::MaterialTextureDeclaration::MaterialTextureDeclaration(const MaterialTextureDeclaration& source)
    : parameterNameId(source.parameterNameId),
      prefix(source.prefix),
      suffix(source.suffix),
      defaultNameId(source.defaultNameId) {
}
