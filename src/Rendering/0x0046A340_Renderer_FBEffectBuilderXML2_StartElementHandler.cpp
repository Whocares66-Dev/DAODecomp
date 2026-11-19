namespace Renderer {
class FBEffectBuilderXML2 {
public:
    void OnStartElement(wchar_t* name, wchar_t** attrs);
    static void __cdecl StartElementHandler(void* userData, wchar_t* name, wchar_t** attrs);
};
}

// FUNCTION: 0x0046A340
void __cdecl Renderer::FBEffectBuilderXML2::StartElementHandler(void* userData, wchar_t* name, wchar_t** attrs) {
    ((FBEffectBuilderXML2*)userData)->OnStartElement(name, attrs);
}
