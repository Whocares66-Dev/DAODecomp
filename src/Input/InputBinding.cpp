// Proven separate from GroupedInputMappings.cpp by GOG .CRT$XCU (slots 2910..2918: 4 MapWithDescriptor
// initializers + 1 COMDAT ECDynArray<InputBinding>::s_default + 4 zeros, followed by GroupedInputMappings'
// own 4 MapWithDescriptor initializers + 4 zeros at slots 2919..2926).

#include "PCH/CorePCH.h"
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Input.h"
#include "InputModeGroup.h"
#include "Input/DeviceStates.h"
#include "Input/StateAnswer.h"
#include "InputModes.h"
#include "InputWord.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"

extern Input *g_input;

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

using namespace ECBase;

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

// FUNCTION: 0x008910E0
inline __declspec(noinline) int *InputBinding::FirstKey(int *out)
{
    *out = firstKey;
    return out;
}

// FUNCTION: 0x008910F0
inline __declspec(noinline) int *InputBinding::SecondKey(int *out)
{
    *out = secondKey;
    return out;
}

// FUNCTION: 0x00891100
int Input::IsKeyValidForBinding(int *index, unsigned int *word)
{
    unsigned int idx = *index;
    InputBinding *b;
    if (idx < bindings.InlineSize())
        b = &bindings.CheckedAt(idx);
    else
        b = (InputBinding *)&ECBase::ECDynArray<Input::Binding>::s_default;
    if (*word != 0)
    {
        // Validated's unused integer argument carries FirstKey's pointer in the
        // executable.
        if (InputWord::Validated(reinterpret_cast<InputWord *>(&word),
                                 reinterpret_cast<int>(b->FirstKey(reinterpret_cast<int *>(&index))),
                                 reinterpret_cast<InputWord *>(word))
                ->value == 0)
            return 0;
    }
    return 1;
}

// FUNCTION: 0x00891170
void Input::Bind(int *key, int input)
{
    unsigned idx = (unsigned)*key;
    Binding *p;
    if (idx < bindings.size())
        p = &bindings[idx];
    else
        p = &ECBase::ECDynArray<Binding>::s_default;
    unsigned int *value = reinterpret_cast<unsigned int *>(
        reinterpret_cast<InputWord *>(&key)->CopyDword(reinterpret_cast<const unsigned int *>(input)));
    *p = *(Binding *)&InputBinding(*value);
}

// FUNCTION: 0x008918E0 ECBase::ECDynArray<InputBinding>::ECDynArray
template ECBase::ECDynArray<InputBinding>::ECDynArray(unsigned int);

typedef ECBase::ECHashMap<int, Input::BindingList>::Base InputBindingMap;

typedef stdext::_Hmap_traits<int, Input::BindingList, InputBindingMap::key_compare, InputBindingMap::allocator_type,
                             false>
    InputBindingMapTraits;

// FUNCTION: 0x008919E0 stdext::_Hash<ListQueue>::_Hash
template __declspec(noinline) stdext::_Hash<InputBindingMapTraits>::_Hash(const InputBindingMap::key_compare &,
                                                                          const InputBindingMap::allocator_type &);

// FUNCTION: 0x00891B40
template <>
ECBase::ECHashMap<int, Input::BindingList>::ECHashMap(Input::BindingList value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(0), defaultValue(value)
{
}

// FUNCTION: 0x00891BC0
Input::Input() : bindings(0), map(BindingList(0))
{
}

// FUNCTION: 0x00891C30
Input *Input::Get()
{
    if (g_input == 0)
    {
        g_input = new Input();
    }
    return g_input;
}

// FUNCTION: 0x00892210
int Input::AppendBinding(const InputWord *key, const int *input)
{
    bindings.push_back((const Binding &)InputBinding(key->value));
    int count = bindings.InlineSize();
    key = (const InputWord *)(count + -1);
    map[*input].push_back(*(unsigned int *)&key);
    return bindings.InlineSize() + -1;
}

// FUNCTION: 0x008922A0
int Input::AppendBindingPair(const InputWord *key1, const InputWord *key2, const int *input)
{
    bindings.push_back((const Binding &)InputBinding(key1->value, key2->value));
    key2 = (const InputWord *)(bindings.InlineSize() - 1);
    map[*input].push_back(*(unsigned int *)&key2);
    return bindings.InlineSize() - 1;
}

// True when any binding of the input is down (a pair binding needs both keys);
// false when the input modes block it.
// FUNCTION: 0x00892340
bool Input::IsDown(int *key)
{
    if (!InputModes::Get()->AllowsInput((unsigned int *)key))
        return false;
    BindingList *list = &map[*key];
    BindingList::Cursor it;
    bool result = false;
    list->GetFirst(&it);
    while (it.second)
    {
        InputBinding *b = &bindings[CurrentBindingIndex(list, &it)];
        if (b->hasSecondKey)
        {
            StateAnswer a, c;
            int k1, k2;
            ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey(&k1), &a);
            ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->SecondKey(&k2), &c);
            result = result || (a.AsBool() && c.AsBool());
        }
        else
        {
            StateAnswer a;
            int k1, k2;
            if (*b->FirstKey(&k1))
            {
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey(&k2), &a);
                result = result || a.AsBool();
            }
        }
        list->GetNext_0xC(&it);
    }
    return result;
}

// FUNCTION: 0x008924F0
int Input::IntValue(int *param_1)
{
    int *key = param_1;
    if (!((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)key))
        return 0;
    BindingList *lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
    InputBinding *b;
    b = (InputBinding *)&bindings[idx];
    int *p = b->FirstKey((int *)&param_1);
    if (*p == 0)
        return 0;
    StateAnswer ans;
    ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&param_1), &ans);
    return ans.AsInt();
}

// FUNCTION: 0x008925B0
float Input::FloatValue(int *param_1)
{
    int *key = param_1;
    if (!((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)key))
        return 0.0f;
    BindingList *lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
    InputBinding *b;
    b = (InputBinding *)&bindings[idx];
    int *p = b->FirstKey((int *)&param_1);
    if (*p == 0)
        return 0.0f;
    StateAnswer ans;
    ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&param_1), &ans);
    return ans.AsFloat();
}

// FUNCTION: 0x00892670
int *Input::AxisPair(int *out, int *key)
{
    int *k = key;
    if (((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)k))
    {
        BindingList *lst = &map[*k];
        unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
        InputBinding *b;
        b = (InputBinding *)&bindings[idx];
        if (*b->FirstKey((int *)&key) != 0)
        {
            if (*b->SecondKey((int *)&key) != 0)
            {
                StateAnswer a;
                StateAnswer c;
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&key), &a);
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->SecondKey((int *)&key), &c);
                int hi = c.AsInt();
                out[0] = a.AsInt();
                out[1] = hi;
                return out;
            }
        }
    }
    out[1] = 0;
    out[0] = 0;
    return out;
}

// FUNCTION: 0x00AD4230 `dynamic initializer for 'DAT_00c3b8e8''
// FUNCTION: 0x00AD8ED0 `dynamic atexit destructor for 'DAT_00c3b8e8''
MapWithDescriptor DAT_00c3b8e8((LocString()));
// FUNCTION: 0x00AD4260 `dynamic initializer for 'DAT_00c3b920''
// FUNCTION: 0x00AD8EE0 `dynamic atexit destructor for 'DAT_00c3b920''
MapWithDescriptor DAT_00c3b920((LocString()));
// FUNCTION: 0x00AD4290 `dynamic initializer for 'DAT_00c3b958''
// FUNCTION: 0x00AD8EF0 `dynamic atexit destructor for 'DAT_00c3b958''
MapWithDescriptor DAT_00c3b958((LocString()));
// FUNCTION: 0x00AD42C0 `dynamic initializer for 'DAT_00c3b990''
// FUNCTION: 0x00AD8F00 `dynamic atexit destructor for 'DAT_00c3b990''
MapWithDescriptor DAT_00c3b990((LocString()));
