#include <intrin.h>
#include "Renderer/FrameBufferFilter.h"

// These headers declare independent STL stand-ins; use the filter's standard types
// for their members while keeping the duplicate declarations in separate namespaces.
namespace Renderer { namespace StageHeaderStd = ::std; namespace ResourceHeaderStd = ::std; }
#define std StageHeaderStd
#include "Renderer/FrameBufferStage.h"
#undef std
#define std ResourceHeaderStd
#include "Renderer/FrameBufferResource.h"
#undef std

namespace std {
template<class T>
struct list {
    int pad[4];
    void push_back(const T& value);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Renderer {
class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
    void AddStage(unsigned int stage);
    void AddResource(void* resource);
};

class FBEffectBuilderXML2 {
public:
    virtual ~FBEffectBuilderXML2();
    void* expat;
    int field8;
    int stateValue;
    std::list<int> items;
    std::vector<unsigned int>* outVec;
    int counter;
    FrameBufferEffect* effect;
    FrameBufferResource* resource;
    FrameBufferStage* stage;
    FrameBufferFilter* filter;

    int PopState();
    void PushState(int state);

    __forceinline void PushErrorState(int state) {
        stateValue = state;
        items.push_back(state);
        ++counter;
    }
    __forceinline bool EndChild(wchar_t* element);
    void OnEndElement(wchar_t* element);
};
}

__forceinline bool Renderer::FBEffectBuilderXML2::EndChild(wchar_t* element) {
    if (_wcsicmp(element, L"Resources") == 0 || _wcsicmp(element, L"implementation") == 0) {
        PopState();
        _ReadBarrier();
        return true;
    }

    if (_wcsicmp(element, L"stage") == 0) {
        if (stage && effect && stage->filtersDirty) {
            effect->AddStage(reinterpret_cast<unsigned int>(stage));
            stage = 0;
            PopState();
            _ReadWriteBarrier();
            return true;
        }
    } else if (_wcsicmp(element, L"filter") == 0) {
        if (filter && effect && filter->enabled) {
            stage->AddFilter(reinterpret_cast<unsigned int>(filter));
            filter = 0;
            PopState();
            _ReadBarrier();
            return true;
        }
    } else {
        return false;
    }

    PushState(10);
    field8 = 6;
    return true;
}

// FUNCTION: 0x00469CC0
void Renderer::FBEffectBuilderXML2::OnEndElement(wchar_t* element) {
    int state = stateValue;
    if (state == 10) return;

    if (_wcsicmp(element, L"Effect") == 0) {
        if (!effect) {
            PushErrorState(10);
            field8 = 6;
            return;
        }
        effect->SetEnabled(false);
        outVec->push_back(reinterpret_cast<const unsigned int&>(effect));
        effect = 0;
        PopState();
        _ReadWriteBarrier();
        return;
    }

    if (state != 11) {
        if (EndChild(element)) return;
        if (stateValue == 4) {
            PopState();
            if (resource) {
                // The original call uses virtual slot 1 without an argument.
                reinterpret_cast<void (__thiscall*)(FrameBufferResource*)>(
                    (*reinterpret_cast<void***>(resource))[1])(resource);
                if (!resource->dirty) {
                    PushState(10);
                    field8 = 6;
                    return;
                }
                effect->AddResource(resource);
                resource = 0;
                _WriteBarrier();
            }
        }
    }
    _WriteBarrier();
}
