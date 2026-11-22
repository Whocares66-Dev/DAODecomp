#include "../../include/General/SafePointerList.h"

// From src/Core/0x004628A0_General_SafePointerList_RemoveReference.cpp
// FUNCTION: 0x004628A0
void General::SafePointerList<Renderer::ObjectNodeLightReference>::RemoveReference(void* ref, unsigned char weak)
{
    unsigned int* begin;
    unsigned int* end;
    ((Core::Core*)&list)->GetVectorRange(&begin, &end);
    unsigned int* it = begin;
    if (begin < end) {
        do {
            if (*it == (unsigned int)ref) {
                ((ECBase::ECDynArray<unsigned int>*)&list)->RemoveAt((unsigned int)(it - begin));
                break;
            }
            ++it;
        } while (it < end);
    }
    if (pad14 != 0) {
        if (weak == 0) {
            pad14 = pad14 - 1;
        }
        if (pad14 == 0) {
            delete this;
        }
    }
}

// From src/Core/0x004629C0_General_SafePointerList_AddReference.cpp
// FUNCTION: 0x004629C0
void General::SafePointerList<Renderer::ObjectNodeLightReference>::AddReference(void* ref, unsigned char weak)
{
    const unsigned int& r = (unsigned int&)ref;
    list.push_back(r);
    if (weak == 0) {
        pad14++;
    }
}

// From src/Core/0x00463010_General_SafePointerList_SafePointerList.cpp
// FUNCTION: 0x00463010
General::SafePointerList<Renderer::ObjectNodeLightReference>::~SafePointerList()
{
    while (!list.empty()) {
        list.back();
        ((General::SafePointer<Renderer::ObjectNodeLightReference>*)*list.back())->operator=(0);
        list.back();
    }
}

// From src/Core/0x0046A5C0_General_SafePointerList_ReleaseStrongReference.cpp
// FUNCTION: 0x0046A5C0
int General::SafePointerList<Renderer::ObjectNodeLightReference>::ReleaseStrongReference()
{
    int count = --pad14;
    if (count == 0) {
        delete this;
        return 0;
    }
    return count;
}

