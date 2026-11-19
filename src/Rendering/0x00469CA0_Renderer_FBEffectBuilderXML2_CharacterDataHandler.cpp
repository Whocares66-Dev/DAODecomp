namespace Renderer {
class FBEffectBuilderXML2 {
public:
    void OnCharacterData(wchar_t* text, int length);
    static void __cdecl CharacterDataHandler(void* userData, wchar_t* text, int length);
};
}

// FUNCTION: 0x00469CA0
void __cdecl Renderer::FBEffectBuilderXML2::CharacterDataHandler(void* userData, wchar_t* text, int length) {
    ((FBEffectBuilderXML2*)userData)->OnCharacterData(text, length);
}
