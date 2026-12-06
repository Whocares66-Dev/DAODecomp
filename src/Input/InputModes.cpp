// The original object 0x0088E690..0x00891090 (InputModeGroup and InputModes
// interleaved, with the std::map and WStringMap instantiations they emit),
// restored in the exe's order. Template instantiations emitted here are marked
// as such: their code comes from the templates, this file only instantiates
// them.
#include "PCH/CorePCH.h"
#include <map>
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "InputModes.h"
#include "InputModeGroup.h"

InputModes *g_inputModes;

// From src/Input/0x0088E690_InputModeGroup_SetAllowAllText.cpp
// FUNCTION: 0x0088E690
void InputModeGroup::SetAllowAllText(bool value)
{
    allowAllText = value;
}

// From src/Input/0x0088EC00_InputModeGroup_AllowsInput.cpp
// FUNCTION: 0x0088EC00
bool InputModeGroup::AllowsInput(unsigned int *key)
{
    return p1.entries.find(*reinterpret_cast<const int *>(key)) != p1.entries.end();
}

// From src/Input/0x0088EC40_InputModeGroup_BarsInput.cpp
// FUNCTION: 0x0088EC40
int InputModeGroup::BarsInput(unsigned int *key)
{
    if (!barUnlistedInputs || AllowsInput(key))
    {
        if (p2.entries.find(*reinterpret_cast<const int *>(key)) == p2.entries.end())
        {
            return 0;
        }
    }
    return 1;
}

// InputModes' groups by name (WStringMap<InputModeGroup>::Map): the only
// std::map<ECString, InputModeGroup> in the exe. Its find and operator[] are
// out of line, called by InputModes::Pop, DefineGroup, Group, Activate, Push
// and Deactivate (the address library had them as InputModes::FindName and
// InputModes::GroupAt).
// FUNCTION: 0x0088ECA0 std::_Tree<std::_Tmap_traits<ECBase::ECString,InputModeGroup>>::find

// From src/Input/0x0088EDE0_InputModes_AllowsInput.cpp
// FUNCTION: 0x0088EDE0
bool InputModes::AllowsInput(unsigned int *input)
{
    volatile bool found = false;
    unsigned i = 0;
    InputModeGroup **slot = slots;
    for (; i < 3; ++i, ++slot)
    {
        if ((*slot))
        {
            if (!(const bool &)found)
            {
                bool result = (*slot)->AllowsInput(input);
                found = false;
                if (result)
                    found = true;
            }
            else
                found = true;
            if ((unsigned char)(*slot)->BarsInput(input))
                return false;
        }
    }

    WStringMap<void *>::Iterator iter;
    for (map.Begin(iter); iter.valid; map.Next(iter))
    {
        if (!(const bool &)found)
        {
            bool result = static_cast<InputModeGroup *>(map.Value(iter))->AllowsInput(input);
            found = false;
            if (result)
                found = true;
        }
        else
            found = true;
        if ((unsigned char)static_cast<InputModeGroup *>(map.Value(iter))->BarsInput(input))
            return false;
    }
    return found;
}

typedef std::_Tree<std::_Tmap_traits<ECBase::ECString, InputModeGroup, std::less<ECBase::ECString>,
                                     std::allocator<std::pair<const ECBase::ECString, InputModeGroup> >, false> >
    GroupTree;

template GroupTree::iterator GroupTree::find(const ECBase::ECString &);

template InputModeGroup &std::map<ECBase::ECString, InputModeGroup>::operator[](const ECBase::ECString &);

// From src/Input/0x0088F1D0_InputModeGroup_AllowsText.cpp
// FUNCTION: 0x0088F1D0
int InputModeGroup::AllowsText(const ECBase::ECString &text)
{
    if (!allowAllText)
    {
        if (allowedText.map.find(text) == allowedText.map.end())
        {
            return false;
        }
    }
    return true;
}

// From src/Input/0x0088F220_InputModeGroup_BarsText.cpp
// FUNCTION: 0x0088F220
int InputModeGroup::BarsText(const ECBase::ECString &text)
{
    if (!barUnlistedText || (unsigned char)AllowsText(text))
    {
        if (barredText.map.find(text) == barredText.map.end())
        {
            return 0;
        }
    }
    return 1;
}

// From src/Input/0x0088F430_InputModes_AllowsText.cpp
// FUNCTION: 0x0088F430
bool InputModes::AllowsText(const ECBase::ECString &text)
{
    volatile bool found = false;
    unsigned i = 0;
    InputModeGroup **slot = slots;
    for (; i < 3; ++i, ++slot)
    {
        if ((*slot))
        {
            if (!(const bool &)found)
            {
                unsigned char result = (unsigned char)(*slot)->AllowsText(text);
                found = false;
                if (result)
                    found = true;
            }
            else
                found = true;
            if ((unsigned char)(*slot)->BarsText(text))
                return false;
        }
    }

    WStringMap<void *>::Iterator iter;
    for (map.Begin(iter); iter.valid; map.Next(iter))
    {
        if (!(const bool &)found)
        {
            unsigned char result = (unsigned char)static_cast<InputModeGroup *>(map.Value(iter))->AllowsText(text);
            found = false;
            if (result)
                found = true;
        }
        else
            found = true;
        if ((unsigned char)static_cast<InputModeGroup *>(map.Value(iter))->BarsText(text))
            return false;
    }
    return found;
}

// The map's value (key and flag) is the caller's temporary (no /GS buffer
// cookie, as the original): built inside the one full expression. From
// src/Input/0x0088F5A0_InputModeGroup_TextSet_Insert.cpp
// FUNCTION: 0x0088F5A0
template <> bool WStringMap<unsigned char>::Insert(const ECBase::ECString &key, const unsigned char &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// From src/Input/0x0088F750_InputModeGroup_AllowInput.cpp
// FUNCTION: 0x0088F750
void InputModeGroup::AllowInput(const unsigned int &input)
{
    const int &key = reinterpret_cast<const int &>(input);
    if (p1.entries.find(key) == p1.entries.end())
    {
        p1.entries.insert(std::pair<const int, bool>(key, true));
    }
}

// From src/Input/0x0088F7B0_InputModeGroup_BarInput.cpp
// FUNCTION: 0x0088F7B0
void InputModeGroup::BarInput(const unsigned int &input)
{
    const int &key = reinterpret_cast<const int &>(input);
    if (p2.entries.find(key) == p2.entries.end())
    {
        p2.entries.insert(std::pair<const int, bool>(key, true));
    }
}

// From src/Input/0x0088F810_InputModeGroup_Allow.cpp
// FUNCTION: 0x0088F810
void InputModeGroup::Allow(const ECBase::ECString &text)
{
    if (allowedText.map.find(text) == allowedText.map.end())
    {
        unsigned char flag = 1;
        allowedText.Insert(text, flag);
    }
}

// From src/Input/0x0088F860_InputModeGroup_Bar.cpp
// FUNCTION: 0x0088F860
void InputModeGroup::Bar(const ECBase::ECString &text)
{
    if (barredText.map.find(text) == barredText.map.end())
    {
        unsigned char flag = 1;
        barredText.Insert(text, flag);
    }
}

// From src/Input/0x0088F8B0_InputModes_Pop.cpp
// FUNCTION: 0x0088F8B0
void InputModes::Pop(const ECBase::ECString &name)
{
    if (groupByName.map.find(name) != groupByName.map.end())
    {
        if (map.map.find(name) != map.map.end())
        {
            map.map.erase(name);
        }
    }
}

// From
// src/Input/0x0088F930_InputModeGroup_TextSet_TextSet_constInputModeGroup_TextSet.cpp
// FUNCTION: 0x0088F930
template <> WStringMap<unsigned char>::WStringMap(const WStringMap &other) : map(other.map), name(other.name)
{
    defaultValue = other.defaultValue;
}

// From src/Input/0x0088F9A0_InputModeGroup_TextSet_TextSet.cpp
// FUNCTION: 0x0088F9A0
template <> WStringMap<unsigned char>::WStringMap(unsigned char defaultValue)
{
    this->defaultValue = defaultValue;
}

// From src/Input/0x0088FA20_InputModeGroup_operator.cpp
// FUNCTION: 0x0088FA20
InputModeGroup &InputModeGroup::operator=(const InputModeGroup &other)
{
    barUnlistedText = other.barUnlistedText;
    barUnlistedInputs = other.barUnlistedInputs;
    p1 = other.p1;
    p2 = other.p2;
    allowAllText = other.allowAllText;
    allowedText = other.allowedText;
    barredText = other.barredText;
    return *this;
}

// From
// src/Input/0x0088FB30_InputModeGroup_InputModeGroup_constInputModeGroup.cpp
// FUNCTION: 0x0088FB30
InputModeGroup::InputModeGroup(const InputModeGroup &other)
    : barUnlistedText(other.barUnlistedText), barUnlistedInputs(other.barUnlistedInputs), p1(other.p1), p2(other.p2),
      allowAllText(other.allowAllText), allowedText(other.allowedText), barredText(other.barredText)
{
}

// From src/Input/0x0088FBF0_InputModeGroup_InputModeGroup.cpp
// FUNCTION: 0x0088FBF0
InputModeGroup::InputModeGroup()
    : barUnlistedText(0), barUnlistedInputs(0), p1(), p2(), allowAllText(0), allowedText(false), barredText(false)
{
}

// From src/Input/0x0088FCB0_InputModeGroup_InputModeGroup.cpp
// FUNCTION: 0x0088FCB0
InputModeGroup::~InputModeGroup()
{
}

// WStringMap<InputModeGroup>::Insert (the library's
// std::map<std::wstring,InputModeGroup>::insert): InputModes' DefineGroup
// 0x00890AE0 calls it with the name and a new group.
// FUNCTION: 0x00890930
template <> bool WStringMap<InputModeGroup>::Insert(const ECBase::ECString &key, const InputModeGroup &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x008909D0 std::map<ECBase::ECString,InputModeGroup>::operator[]

// From src/Input/0x00890AE0_InputModes_DefineGroup.cpp
// FUNCTION: 0x00890AE0
void InputModes::DefineGroup(const ECBase::ECString &name)
{
    if (groupByName.map.find(name) == groupByName.map.end())
    {
        groupByName.Insert(name, InputModeGroup());
    }
}

// From src/Input/0x00890C60_InputModes_Group.cpp
// FUNCTION: 0x00890C60
InputModeGroup &InputModes::Group(const ECBase::ECString &name)
{
    bool defined = groupByName.map.find(name) != groupByName.map.end();
    (void)defined;
    return groupByName.map[name];
}

// From src/Input/0x00890CA0_InputModes_Activate.cpp
// FUNCTION: 0x00890CA0
void InputModes::Activate(int *slot, const ECBase::ECString &name)
{
    GroupByName::Map::iterator groupsEnd = groupByName.map.end();
    if (groupByName.map.find(name) != groupsEnd)
    {
        WStringMap<void *>::Map::iterator pushedEnd = map.map.end();
        if (map.map.find(name) == pushedEnd)
        {
            InputModeGroup *group = &groupByName.map[name];
            if (slots[*slot] != group)
            {
                slots[*slot] = &groupByName.map[name];
            }
        }
    }
}

// From src/Input/0x00890D40_InputModes_Push.cpp
// FUNCTION: 0x00890D40
void InputModes::Push(const ECBase::ECString *name)
{
    if (groupByName.map.find(*name) != groupByName.map.end())
    {
        InputModeGroup *group = &groupByName.map[*name];
        for (unsigned i = 0; i < 3; ++i)
        {
            if (slots[i] == group)
            {
                return;
            }
        }
        map.map[*name] = group;
    }
}

// From src/Input/0x00890DB0_InputModes_Deactivate.cpp
// FUNCTION: 0x00890DB0
void InputModes::Deactivate(int *slot, const ECBase::ECString &name)
{
    GroupByName::Map::iterator end = groupByName.map.end();
    if (groupByName.map.find(name) != end)
    {
        InputModeGroup *group = &groupByName.map[name];
        if (slots[*slot] == group)
        {
            slots[*slot] = 0;
        }
    }
}

// InputModes' groups by name are WStringMap<InputModeGroup> (the library's
// InputModes::GroupByName).
// FUNCTION: 0x00890E50
template <> WStringMap<InputModeGroup>::WStringMap(InputModeGroup defaultValue)
{
    this->defaultValue = defaultValue;
}

// InputModes' groups by name are WStringMap<InputModeGroup> (the library's
// InputModes::GroupByName).
// FUNCTION: 0x00890F00
template <> WStringMap<InputModeGroup>::~WStringMap()
{
}

// From src/Input/0x00890F90_InputModes_InputModes.cpp
// FUNCTION: 0x00890F90
InputModes::InputModes() : groupByName(InputModeGroup()), map(0)
{
    slots[0] = 0;
    slots[1] = 0;
    slots[2] = 0;
}

// From src/Input/0x00891010_InputModes_Get.cpp
// FUNCTION: 0x00891010
InputModes *InputModes::Get()
{
    if (g_inputModes == 0)
    {
        g_inputModes = new InputModes();
    }
    return g_inputModes;
}

// FUNCTION: 0x00AD4170 `dynamic initializer for 'DAT_00c3b804''
// FUNCTION: 0x00AD8E90 `dynamic atexit destructor for 'DAT_00c3b804''
MapWithDescriptor DAT_00c3b804((LocString()));
// FUNCTION: 0x00AD41A0 `dynamic initializer for 'DAT_00c3b83c''
// FUNCTION: 0x00AD8EA0 `dynamic atexit destructor for 'DAT_00c3b83c''
MapWithDescriptor DAT_00c3b83c((LocString()));
// FUNCTION: 0x00AD41D0 `dynamic initializer for 'DAT_00c3b874''
// FUNCTION: 0x00AD8EB0 `dynamic atexit destructor for 'DAT_00c3b874''
MapWithDescriptor DAT_00c3b874((LocString()));
// FUNCTION: 0x00AD4200 `dynamic initializer for 'DAT_00c3b8ac''
// FUNCTION: 0x00AD8EC0 `dynamic atexit destructor for 'DAT_00c3b8ac''
MapWithDescriptor DAT_00c3b8ac((LocString()));
