// InputNames: the table of input word names (0x00881AA0, 0x00882010 -
// 0x00882350).
#include "InputNames.h"

// FUNCTION: 0x00881AA0
bool InputNames::HasName(const ECBase::ECString &name)
{
    return byName.map.find(name) != byName.map.end();
}

// FUNCTION: 0x00882010
void InputNames::Register(const unsigned int *word, const ECBase::ECString &name)
{
    if (byWord.Entries().find(*word) == byWord.Entries().end())
    {
    }
    byWord.Entries()[*word] = name;
    byName.map[name].value = *word;
}

// FUNCTION: 0x008820F0
unsigned int *InputNames::WordOf(unsigned int *out, const ECBase::ECString &name)
{
    if (byName.map.find(name) == byName.map.end())
    {
        *out = 0;
        return out;
    }
    *out = byName.map[name].value;
    return out;
}

// FUNCTION: 0x00882160
InputNames::NameByWord::NameByWord(ECBase::ECString text)
{
    this->text = text;
}

// FUNCTION: 0x00882200
template <> WStringMap<InputNames::Word>::WStringMap(InputNames::Word defaultValue)
{
    this->defaultValue = defaultValue;
}

// FUNCTION: 0x00882280
InputNames::InputNames() : byWord(ECBase::ECString()), byName(Word())
{
}

// FUNCTION: 0x008822F0
InputNames::~InputNames()
{
}

// FUNCTION: 0x00882350
InputNames *InputNames::Get()
{
    static InputNames s_instance;
    return &s_instance;
}

// From src/Input/0x00882070_InputNames_NameOf.cpp
// FUNCTION: 0x00882070
ECBase::ECString InputNames::NameOf(const unsigned int *word)
{
    if (byWord.Entries().find(*word) == byWord.Entries().end())
    {
        return ECBase::ECString(L"---<ERROR - Unregistered value >---");
    }
    ECBase::ECString &name = byWord.Entries()[*word];
    return name;
}

// Folded with WStringMap<?>::~WStringMap (0x00461370).
template <> inline __declspec(noinline) WStringMap<InputNames::Word>::~WStringMap()
{
}
