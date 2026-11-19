// Candidate for 0x0046A1B0 Renderer::FBEffectBuilderXML2::EndElementHandler. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FBEffectBuilderXML2 {
public:
    void OnEndElement(wchar_t* name);
    static void __cdecl EndElementHandler(void* userData, wchar_t* name);
};
}

// FUNCTION: 0x0046A1B0
void __cdecl Renderer::FBEffectBuilderXML2::EndElementHandler(void* userData, wchar_t* name) {
    ((Renderer::FBEffectBuilderXML2*)userData)->OnEndElement(name);
}
