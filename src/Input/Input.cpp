// The original translation unit of the object 0x00891090..0x00891100 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Input.h"
#include "InputModeGroup.h"
#include "Input/DeviceStates.h"
#include "Input/StateAnswer.h"
#include <windows.h>
#include "InputModes.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "InputMapper.h"
#include "CClientOptions.h"
#include "CRules.h"

Input *g_input;

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

// The executable calls this instantiation out of line.
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &);

template __declspec(noinline) __declspec(noalias) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor);

static __forceinline unsigned int &CurrentBindingIndex(Input::BindingList *list,
                                                       const Input::BindingList::Cursor *__restrict cursor)
{
    if (cursor->second)
        return *cursor->first;
    return list->defaultValue;
}

#include "Input/InputBinding.h"

// FUNCTION: 0x00891090
InputBinding::InputBinding()
{
    firstKey = 0;
    secondKey = 0;
    hasFirstKey = 0;
    hasSecondKey = 0;
}

// FUNCTION: 0x008910A0
InputBinding::InputBinding(int key)
{
    firstKey = key;
    secondKey = 0;
    hasFirstKey = 1;
    hasSecondKey = 0;
}

// FUNCTION: 0x008910C0
InputBinding::InputBinding(int key1, int key2)
{
    firstKey = key1;
    secondKey = key2;
    hasFirstKey = 1;
    hasSecondKey = 1;
}

typedef ECBase::ECHashMap<int, Input::BindingList>::Base InputBindingMap;

typedef stdext::_Hmap_traits<int, Input::BindingList, InputBindingMap::key_compare, InputBindingMap::allocator_type,
                             false>
    InputBindingMapTraits;

// Folded ICF bodies for unsigned int list/queue operations (0x004DF670, 0x0071C190, 0x007D7B80).
template <> inline __declspec(noinline) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

// FUNCTION: 0x008910E0
int *InputBinding::FirstKey(int *out)
{
    *out = firstKey;
    return out;
}

// FUNCTION: 0x008910F0
int *InputBinding::SecondKey(int *out)
{
    *out = secondKey;
    return out;
}
