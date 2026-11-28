#include "General/SafePointerList.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

// These vector operations have separate call targets in the executable.
template <> void ECBase::ECDynArray<LightPointer *>::GetRange(LightPointer ***, LightPointer ***);
template <> void std::vector<LightPointer *>::push_back(LightPointer *const &);
template <> LightPointer *&std::vector<LightPointer *>::back();
template <> bool std::vector<LightPointer *>::empty() const;
template <> __declspec(nothrow) void std::vector<LightPointer *>::_Tidy();

template <> General::SafePointerList<Renderer::ObjectNodeLightReference>::~SafePointerList();

// From src/Core/0x004628A0_General_SafePointerList_RemoveReference.cpp
// FUNCTION: 0x004628A0
template <>
void General::SafePointerList<Renderer::ObjectNodeLightReference>::RemoveReference(LightPointer *ref,
                                                                                   unsigned char weak)
{
    LightPointer **begin;
    LightPointer **end;
    ((ECBase::ECDynArray<LightPointer *> *)&list)->GetRange(&begin, &end);
    LightPointer **it = begin;
    if (begin < end)
    {
        do
        {
            if (*it == ref)
            {
                ((ECBase::ECDynArray<unsigned int> *)&list)->RemoveAt((unsigned int)(it - begin));
                break;
            }
            ++it;
        } while (it < end);
    }
    if (strongCount != 0)
    {
        if (weak == 0)
        {
            strongCount = strongCount - 1;
        }
        if (strongCount == 0)
        {
            delete this;
        }
    }
}

// From src/Core/0x004629C0_General_SafePointerList_AddReference.cpp
// FUNCTION: 0x004629C0
template <>
void General::SafePointerList<Renderer::ObjectNodeLightReference>::AddReference(LightPointer *ref, unsigned char weak)
{
    list.push_back(ref);
    if (weak == 0)
    {
        strongCount++;
    }
}

// From src/Core/0x00463010_General_SafePointerList_SafePointerList.cpp
// FUNCTION: 0x00463010
template <> General::SafePointerList<Renderer::ObjectNodeLightReference>::~SafePointerList()
{
    while (!list.empty())
    {
        list.back();
        *list.back() = 0;
        list.back();
    }
}

// From src/Core/0x0046A5C0_General_SafePointerList_ReleaseStrongReference.cpp
// FUNCTION: 0x0046A5C0
template <> int General::SafePointerList<Renderer::ObjectNodeLightReference>::ReleaseStrongReference()
{
    int count = --strongCount;
    if (count == 0)
    {
        delete this;
        return 0;
    }
    return count;
}
