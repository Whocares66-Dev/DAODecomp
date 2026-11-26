#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FrameBufferResource.h"
#include "ECBase/ECString.h"
#include <wchar.h>

template<> void std::list<int>::push_back(const int&);

namespace Renderer {
FrameBufferResource* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
void __cdecl QueueFBEffectRequest(FrameBufferEffect* owner, const ECBase::ECString& file, const ECBase::ECString& effect);
}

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
