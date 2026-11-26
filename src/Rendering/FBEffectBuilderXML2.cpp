#include "Renderer/FBEffectBuilderXML2.h"
#include <list>

// From src/Rendering/0x004698E0_Renderer_FBEffectBuilderXML2_FBEffectBuilderXML2.cpp
// FUNCTION: 0x004698E0
Renderer::FBEffectBuilderXML2::~FBEffectBuilderXML2() {
}

// From src/Rendering/0x00469CA0_Renderer_FBEffectBuilderXML2_CharacterDataHandler.cpp
// FUNCTION: 0x00469CA0
void __cdecl Renderer::FBEffectBuilderXML2::CharacterDataHandler(void* userData, wchar_t* text, int length) {
    ((FBEffectBuilderXML2*)userData)->OnCharacterData(text, length);
}

// From src/Rendering/0x0046A1B0_Renderer_FBEffectBuilderXML2_EndElementHandler.cpp
// FUNCTION: 0x0046A1B0
void __cdecl Renderer::FBEffectBuilderXML2::EndElementHandler(void* userData, wchar_t* name) {
    ((Renderer::FBEffectBuilderXML2*)userData)->OnEndElement(name);
}

// From src/Rendering/0x0046A340_Renderer_FBEffectBuilderXML2_StartElementHandler.cpp
// FUNCTION: 0x0046A340
void __cdecl Renderer::FBEffectBuilderXML2::StartElementHandler(void* userData, wchar_t* name, wchar_t** attrs) {
    ((FBEffectBuilderXML2*)userData)->OnStartElement(name, attrs);
}
