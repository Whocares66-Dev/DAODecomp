// The original object 0x0088E690..0x00891090 (InputModeGroup and InputModes
// interleaved, with the std::map and WStringMap instantiations they emit),
// restored in the exe's order. Template instantiations emitted here are marked
// as such: their code comes from the templates, this file only instantiates
// them.
#include "PCH/CorePCH.h"
#include "MapWithDescriptor.h"
#include "InputModes.h"

InputModes *g_inputModes;

// Group queries return an int, but the mode checks only its low byte.
static inline bool InputFlagSet(unsigned char flag)
{
    return flag != 0;
}

// FUNCTION: 0x0088E690
void InputModeGroup::SetAllowAllText(bool value)
{
    allowAllText = value;
}

// FUNCTION: 0x0088EC00
bool InputModeGroup::AllowsInput(const int *key)
{
    return allowedInputs.entries.find(*key) != allowedInputs.entries.end();
}

// FUNCTION: 0x0088EC40
int InputModeGroup::BarsInput(const int *key)
{
    if (!barUnlistedInputs || AllowsInput(key))
    {
        if (barredInputs.entries.find(*key) == barredInputs.entries.end())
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

// FUNCTION: 0x0088EDE0
bool InputModes::AllowsInput(const int *input)
{
    bool found = false;
    unsigned i = 0;
    InputModeGroup **slot = slots;
    for (; i < 3; ++i, ++slot)
    {
        if (*slot)
        {
            found = found || (*slot)->AllowsInput(input);
            if (InputFlagSet((*slot)->BarsInput(input)))
                return false;
        }
    }

    WStringMap<InputModeGroup *>::Iterator iter;
    for (map.Begin(iter); iter.valid; map.Next(iter))
    {
        found = found || map.Value(iter)->AllowsInput(input);
        if (InputFlagSet(map.Value(iter)->BarsInput(input)))
            return false;
    }
    return found;
}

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

// FUNCTION: 0x0088F220
int InputModeGroup::BarsText(const ECBase::ECString &text)
{
    if (!barUnlistedText || InputFlagSet(AllowsText(text)))
    {
        if (barredText.map.find(text) == barredText.map.end())
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x0088F430
bool InputModes::AllowsText(const ECBase::ECString &text)
{
    bool found = false;
    unsigned i = 0;
    InputModeGroup **slot = slots;
    for (; i < 3; ++i, ++slot)
    {
        if (*slot)
        {
            found = found || InputFlagSet((*slot)->AllowsText(text));
            if (InputFlagSet((*slot)->BarsText(text)))
                return false;
        }
    }

    WStringMap<InputModeGroup *>::Iterator iter;
    for (map.Begin(iter); iter.valid; map.Next(iter))
    {
        found = found || InputFlagSet(map.Value(iter)->AllowsText(text));
        if (InputFlagSet(map.Value(iter)->BarsText(text)))
            return false;
    }
    return found;
}

// FUNCTION: 0x0088F5A0 WStringMap<unsigned char>::Insert

// FUNCTION: 0x0088F750
void InputModeGroup::AllowInput(const int &input)
{
    if (allowedInputs.entries.find(input) == allowedInputs.entries.end())
    {
        allowedInputs.entries.insert(std::pair<const int, bool>(input, true));
    }
}

// FUNCTION: 0x0088F7B0
void InputModeGroup::BarInput(const int &input)
{
    if (barredInputs.entries.find(input) == barredInputs.entries.end())
    {
        barredInputs.entries.insert(std::pair<const int, bool>(input, true));
    }
}

// FUNCTION: 0x0088F810
void InputModeGroup::Allow(const ECBase::ECString &text)
{
    if (allowedText.map.find(text) == allowedText.map.end())
    {
        unsigned char flag = 1;
        allowedText.Insert(text, flag);
    }
}

// FUNCTION: 0x0088F860
void InputModeGroup::Bar(const ECBase::ECString &text)
{
    if (barredText.map.find(text) == barredText.map.end())
    {
        unsigned char flag = 1;
        barredText.Insert(text, flag);
    }
}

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

// FUNCTION: 0x0088F930
template <>
WStringMap<unsigned char>::WStringMap(const WStringMap &other)
    : map(other.map), name(other.name), defaultValue(other.defaultValue)
{
}

// FUNCTION: 0x0088F9A0 WStringMap<unsigned char>::WStringMap(unsigned char)

// FUNCTION: 0x0088FA20
InputModeGroup &InputModeGroup::operator=(const InputModeGroup &other)
{
    barUnlistedText = other.barUnlistedText;
    barUnlistedInputs = other.barUnlistedInputs;
    allowedInputs = other.allowedInputs;
    barredInputs = other.barredInputs;
    allowAllText = other.allowAllText;
    allowedText = other.allowedText;
    barredText = other.barredText;
    return *this;
}

// FUNCTION: 0x0088FB30
InputModeGroup::InputModeGroup(const InputModeGroup &other)
    : barUnlistedText(other.barUnlistedText), barUnlistedInputs(other.barUnlistedInputs),
      allowedInputs(other.allowedInputs), barredInputs(other.barredInputs), allowAllText(other.allowAllText),
      allowedText(other.allowedText), barredText(other.barredText)
{
}

// FUNCTION: 0x0088FBF0
InputModeGroup::InputModeGroup()
    : barUnlistedText(0), barUnlistedInputs(0), allowedInputs(), barredInputs(), allowAllText(0), allowedText(false),
      barredText(false)
{
}

// FUNCTION: 0x0088FCB0
InputModeGroup::~InputModeGroup()
{
}

// FUNCTION: 0x00890930 WStringMap<InputModeGroup>::Insert

// FUNCTION: 0x008909D0 std::map<ECBase::ECString,InputModeGroup>::operator[]

// FUNCTION: 0x00890AE0
void InputModes::DefineGroup(const ECBase::ECString &name)
{
    if (groupByName.map.find(name) == groupByName.map.end())
    {
        groupByName.Insert(name, InputModeGroup());
    }
}

// FUNCTION: 0x00890C60
InputModeGroup &InputModes::Group(const ECBase::ECString &name)
{
    bool defined = groupByName.map.find(name) != groupByName.map.end();
    (void)defined;
    return groupByName.map[name];
}

// FUNCTION: 0x00890CA0
void InputModes::Activate(const int *slot, const ECBase::ECString &name)
{
    GroupByName::Map::iterator groupsEnd = groupByName.map.end();
    if (groupByName.map.find(name) != groupsEnd)
    {
        WStringMap<InputModeGroup *>::Map::iterator pushedEnd = map.map.end();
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

// FUNCTION: 0x00890DB0
void InputModes::Deactivate(const int *slot, const ECBase::ECString &name)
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

// FUNCTION: 0x00890E50 WStringMap<InputModeGroup>::WStringMap

// FUNCTION: 0x00890F00 WStringMap<InputModeGroup>::~WStringMap

// FUNCTION: 0x00890F90
InputModes::InputModes() : groupByName(InputModeGroup()), map(0)
{
    slots[0] = 0;
    slots[1] = 0;
    slots[2] = 0;
}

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
