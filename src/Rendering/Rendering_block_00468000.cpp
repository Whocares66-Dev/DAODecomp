#include "ECStack.h"
#include "dao_vc8_intrin.h"
#include "Renderer/FrameBufferResource.h"
#include <vector>
#include <list>
#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

template<class T> T* ECStack<T>::Top(Cursor* cursor)
{
    if (this->empty()) {
        cursor->second = false;
        return &this->unkC;
    }
    cursor->first = this->end();
    --cursor->first;
    cursor->second = true;
    return &*cursor->first;
}

template<> void std::vector<unsigned int>::push_back(const unsigned int&);
template<> void std::list<int>::push_back(const int&);

namespace Renderer {
// Only the members used by this callback are needed here. Keep the real VC8
// string and container types without the legacy headers' namespace rewrites.
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    bool enabled;
};

class FrameBufferStage {
public:
    virtual ~FrameBufferStage();
    void AddFilter(unsigned int filter);
    std::wstring name;
    int event;
    bool filtersDirty;
    std::vector<unsigned int> filterIds;
};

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
    int unk1C; // The callback accesses outVec at 0x20.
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

namespace Renderer {

}

extern "C" void __cdecl _invalid_parameter_noinfo(void);



extern Renderer::LightSlot* DAT_00C1EF24;

void operator delete(void* p);

namespace Renderer {
class LightGroup : public ECBase::ECDynArray<unsigned int> {
public:
    void RemoveSlot(unsigned int index);
};
}

// From src/Rendering/0x00469870_ECStack_Top.cpp
// FUNCTION: 0x00469870 ECStack<int>::Top
template int* ECStack<int>::Top(Cursor* cursor);

// From src/Rendering/0x00469CC0_Renderer_FBEffectBuilderXML2_OnEndElement.cpp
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

// From src/Rendering/0x0046AD40_Renderer_LightGroup_RemoveSlot.cpp
// FUNCTION: 0x0046AD40
void Renderer::LightGroup::RemoveSlot(unsigned int index)
{
    Renderer::LightSlot* slot;
    Renderer::LightSlot** p;
    if (index < size())
        p = (Renderer::LightSlot**)&(*this)[index];
    else
        p = &DAT_00C1EF24;
    slot = *p;
    if (slot != 0) {
        slot->~LightSlot();
        operator delete(slot);
    }
    RemoveAt(index);
}
