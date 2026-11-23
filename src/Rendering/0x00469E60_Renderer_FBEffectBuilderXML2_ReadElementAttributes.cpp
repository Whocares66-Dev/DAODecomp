// Keep string construction and cleanup out of line, as in the original caller.
// Its cleanup uses potentially throwing destructors and retains the EH state stores.
#pragma inline_depth(0)
#define __forceinline __declspec(noinline) inline
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline

// These renderer headers each supply incompatible legacy STL stand-ins.
// Isolate their dependency names while adopting the renderer declarations unchanged.
#define std FrameBufferFilterStd
#define ECBase FrameBufferFilterECBase
#include "Renderer/FrameBufferFilter.h"
#undef ECBase
#undef std
#define std FrameBufferStageStd
#include "Renderer/FrameBufferStage.h"
#undef std
#include <list>

extern ECBase::ECString g_emptyString;

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl _wtoi(const wchar_t* s);

namespace Graphics { class MaterialObjectInstance; }

namespace Renderer {
extern char g_readCinematicsElements;
int __cdecl ParseFBEffectEvent(const wchar_t* eventName);

class FrameBufferEffect {
public:
    static FrameBufferEffect* __cdecl Create(const wchar_t* name);
    char pad0[0x80];
    int layer;
    int minlod;
    bool availability;
};

class FrameBufferResource;
class FBEffectBuilderXML2 {
public:
    virtual ~FBEffectBuilderXML2();
    void PushState(int state);
    void* expat;
    int field8;
    int stateValue;
    std::list<int> items;
    int unk1C; // Preserve the following renderer members at their original offsets.
    void* outVec;
    int counter;
    FrameBufferEffect* effect;
    FrameBufferResource* resource;
    FrameBufferStage* stage;
    FrameBufferFilter* filter;
    __forceinline void PushErrorState(int state) {
        stateValue = state;
        items.push_back(state);
        ++counter;
        field8 = 4;
    }
    void ReadElementAttributes(wchar_t** attrs);
};
}

// The original string stand-in triggered the same stack-cookie protection.
#pragma strict_gs_check(on)
// FUNCTION: 0x00469E60
void Renderer::FBEffectBuilderXML2::ReadElementAttributes(wchar_t** attrs) {
    if (stateValue == 10) {
        return;
    }
    switch (stateValue) {
    case 1:
        if (_wcsicmp(attrs[0], L"id") == 0) {
            effect = FrameBufferEffect::Create(attrs[1]);
        } else {
            int errorState = 10;
            stateValue = 10;
            items.push_back(errorState);
            ++counter;
            field8 = 4;
        }
        if (effect != 0 && attrs[2] != 0) {
            int i = 2;
            do {
                if (_wcsicmp(attrs[i], L"layer") == 0) {
                    effect->layer = _wtoi(attrs[i + 1]);
                }
                if (_wcsicmp(attrs[i], L"domain") == 0 &&
                    _wcsicmp(attrs[i + 1], L"cinematics") == 0 &&
                    g_readCinematicsElements == 0) {
                    PushState(0xb);
                }
                if (_wcsicmp(attrs[i], L"minlod") == 0) {
                    effect->minlod = _wtoi(attrs[i + 1]);
                }
                if (_wcsicmp(attrs[i], L"availability") == 0) {
                    int availability = _wtoi(attrs[i + 1]);
                    bool available = availability > 0;
                    effect->availability = available;
                }
                i = i + 2;
            } while (attrs[i] != 0);
        }
        return;
    case 6:
        if (_wcsicmp(attrs[0], L"id") == 0 && attrs[2] != 0 &&
            _wcsicmp(attrs[2], L"event") == 0) {
            goto buildStage;
        }
        {
            int errorState = 10;
            stateValue = 10;
            items.push_back(errorState);
            ++counter;
            field8 = 4;
        }
        return;
    case 7:
        if (attrs[0] != 0 && _wcsicmp(attrs[0], L"id") == 0) {
            goto buildFilter;
        }
        {
            int errorState = 10;
            stateValue = 10;
            items.push_back(errorState);
            ++counter;
            field8 = 4;
        }
        return;
    default:
        return;
    }
buildStage: {
        std::wstring stageName(attrs[1]);
        stage = new FrameBufferStage(reinterpret_cast<const FrameBufferStageStd::wstring&>(stageName), ParseFBEffectEvent(attrs[3]));
        return;
    }

buildFilter:
    std::wstring name(attrs[1]);
    // Copy the pool-backed base directly, retaining the original basic_string call.
    ECBase::PoolString material(g_emptyString);
    if (attrs[2] != 0) {
        for (int i = 2; i < 5; i += 2) {
            if (_wcsicmp(attrs[i], L"material") == 0) {
                material.assign(attrs[i + 1]);
                break;
            }
        }
    }
    filter = new FrameBufferFilter(reinterpret_cast<FrameBufferFilterStd::wstring*>(&name), reinterpret_cast<FrameBufferFilterECBase::ECString*>(&material));
}
