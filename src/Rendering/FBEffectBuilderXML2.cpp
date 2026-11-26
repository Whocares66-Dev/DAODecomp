#include "Renderer/FBEffectBuilderXML2.h"
#include <list>
#include "Renderer/FrameBufferResource.h"
#include "ECBase/ECString.h"
#include <wchar.h>

template <> void std::list<int>::push_back(const int&);

namespace Renderer
{
FrameBufferResource* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
void __cdecl QueueFBEffectRequest(
    FrameBufferEffect* owner, const ECBase::ECString& file, const ECBase::ECString& effect);
}

// From src/Rendering/0x004698E0_Renderer_FBEffectBuilderXML2_FBEffectBuilderXML2.cpp

// FUNCTION: 0x004698E0
Renderer::FBEffectBuilderXML2::~FBEffectBuilderXML2() { }

// From src/Rendering/0x00469CA0_Renderer_FBEffectBuilderXML2_CharacterDataHandler.cpp
// FUNCTION: 0x00469CA0
void __cdecl Renderer::FBEffectBuilderXML2::CharacterDataHandler(void* userData, wchar_t* text, int length)
{
    ((FBEffectBuilderXML2*)userData)->OnCharacterData(text, length);
}

// From src/Rendering/0x0046A1B0_Renderer_FBEffectBuilderXML2_EndElementHandler.cpp
// FUNCTION: 0x0046A1B0
void __cdecl Renderer::FBEffectBuilderXML2::EndElementHandler(void* userData, wchar_t* name)
{
    ((Renderer::FBEffectBuilderXML2*)userData)->OnEndElement(name);
}

// From src/Rendering/0x0046A340_Renderer_FBEffectBuilderXML2_StartElementHandler.cpp
// FUNCTION: 0x0046A340
void __cdecl Renderer::FBEffectBuilderXML2::StartElementHandler(void* userData, wchar_t* name, wchar_t** attrs)
{
    ((FBEffectBuilderXML2*)userData)->OnStartElement(name, attrs);
}

// From src/Rendering/0x00469980_Renderer_FBEffectBuilderXML2_StartResourceElement.cpp
// FUNCTION: 0x00469980
void Renderer::FBEffectBuilderXML2::StartResourceElement(wchar_t* element, wchar_t** attrs)
{
    if (!element || !attrs)
        return;
    int st = stateValue;
    if (st != 4)
        return;
    if (_wcsicmp(attrs[0], L"id") != 0) {
        int s = 10;
        stateValue = s;
        items.push_back(s);
        ++counter;
        field8 = 3;
        return;
    }
    int kind;
    if (_wcsicmp(element, L"target") == 0) {
        kind = 0;
        goto create;
    }
    while (element != 0) {
        if (_wcsicmp(element, L"float") == 0) {
            kind = 3;
            break;
        }
        if (_wcsicmp(element, L"vector4f") == 0) {
            kind = 4;
            break;
        }
        if (_wcsicmp(element, L"runtime") == 0) {
            kind = 5;
            break;
        }
        if (_wcsicmp(element, L"requires") == 0) {
            if (_wcsicmp(attrs[2], L"effectid") == 0 && attrs[3]) {
                QueueFBEffectRequest(effect, attrs[1], attrs[3]);
            } else {
                PushState(10);
                field8 = 3;
            }
            return;
        }
        if (_wcsicmp(element, L"backbuffer") == 0) {
            kind = 1;
            break;
        }
        PushState(10);
        field8 = 2;
        return;
    }
create:
    resource = CreateFrameBufferResource(attrs[1], kind);
    if (!resource) {
        PushState(10);
        field8 = 2;
        return;
    }
    for (int i = 2; attrs[i]; i += 2) {
        resource->SetAttribute(attrs[i], attrs[i + 1]);
    }
}
