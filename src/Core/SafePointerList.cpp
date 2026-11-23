#include "../../include/General/SafePointerList.h"
#include "General/SafePointer.h"

namespace Core {
class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
};
}

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

// These vector operations have separate call targets in the executable.
template<> void std::vector<LightPointer*>::push_back(LightPointer* const&);
template<> LightPointer*& std::vector<LightPointer*>::back();
template<> bool std::vector<LightPointer*>::empty() const;
template<> __declspec(nothrow) void std::vector<LightPointer*>::_Tidy();

// From src/Core/0x004628A0_General_SafePointerList_RemoveReference.cpp
// FUNCTION: 0x004628A0
void General::SafePointerList<Renderer::ObjectNodeLightReference>::RemoveReference(LightPointer* ref, unsigned char weak)
{
    LightPointer** begin;
    LightPointer** end;
    ((Core::Core*)&list)->GetVectorRange(&begin, &end);
    LightPointer** it = begin;
    if (begin < end) {
        do {
            if (*it == ref) {
                ((ECBase::ECDynArray<unsigned int>*)&list)->RemoveAt((unsigned int)(it - begin));
                break;
            }
            ++it;
        } while (it < end);
    }
    if (strongCount != 0) {
        if (weak == 0) {
            strongCount = strongCount - 1;
        }
        if (strongCount == 0) {
            delete this;
        }
    }
}

// From src/Core/0x004629C0_General_SafePointerList_AddReference.cpp
// FUNCTION: 0x004629C0
void General::SafePointerList<Renderer::ObjectNodeLightReference>::AddReference(LightPointer* ref, unsigned char weak)
{
    list.push_back(ref);
    if (weak == 0) {
        strongCount++;
    }
}

// From src/Core/0x00463010_General_SafePointerList_SafePointerList.cpp
// FUNCTION: 0x00463010
General::SafePointerList<Renderer::ObjectNodeLightReference>::~SafePointerList()
{
    while (!list.empty()) {
        list.back();
        *list.back() = 0;
        list.back();
    }
}

// From src/Core/0x0046A5C0_General_SafePointerList_ReleaseStrongReference.cpp
// FUNCTION: 0x0046A5C0
int General::SafePointerList<Renderer::ObjectNodeLightReference>::ReleaseStrongReference()
{
    int count = --strongCount;
    if (count == 0) {
        delete this;
        return 0;
    }
    return count;
}

