// The original translation unit of the object 0x0087B970..0x0087D9E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "InputMapper.h"
#include "Map.h"
#include "LocString.h"
#include "Input/DeviceStates.h"
#include "InputModes.h"
#include "RawInputMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"

InputMapper *g_inputMapper;

// GOG calls list::push_back at 0x00698C30 and the input cursor constructor at 0x005389F0.
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &);

extern template __declspec(noalias) std::pair<std::list<unsigned int>::iterator, bool>::pair();

// From src/Input/0x0087B630_InputMapper_Entry_Entry.cpp
// FUNCTION: 0x0087B630
InputMapper::Entry::Entry(KeyWord k, ECBase::ECString t, bool ignore) : key(k), text(t), ignoreModifiers(ignore)
{
}

// FUNCTION: 0x0087B6B0 std::vector<InputMapper::Entry>::size

// FUNCTION: 0x0087B970
int InputMapper::IsKeyValidForEntry(unsigned index, InputWord *key)
{
    Entry &entry = texts[index];
    if (key->value != 0)
    {
        InputWord state = entry.key.state;
        KeyWord empty;
        if (!(empty != MergeEvent(key, state)))
            return 0;
    }
    return 1;
}

// FUNCTION: 0x0087C840 ECBase::ECDynArray<InputMapper::Entry>::ECDynArray

// FUNCTION: 0x0087C8C0 ECBase::ECDynArray<ECInput::Event>::ECDynArray

static inline unsigned int &CurrentIndex(ECBase::ECList<unsigned int> *list,
                                         const ECBase::ECList<unsigned int>::Cursor *cursor)
{
    if (cursor->second)
        return *cursor->first;
    return list->defaultValue;
}

// Turns each listed mapping whose text the active input modes allow into its
// message; stops at a text that names none.
// FUNCTION: 0x0087C950
void InputMapper::CollectMessages(ECBase::ECList<unsigned int> *entries, std::vector<Messages::Message *> *out)
{
    ECBase::ECList<unsigned int>::Cursor it;
    entries->GetFirst(&it);
    while (it.second)
    {
        ECBase::ECString text(texts[CurrentIndex(entries, &it)].text);
        if (InputModes::Get()->AllowsText(text))
        {
            Messages::Message *message = Messages::FromBindingText(text);
            if (!message)
                break;
            out->push_back(message);
        }
        entries->GetNext_0xC(&it);
    }
}

// FUNCTION: 0x0087CFB0 Map<InputMapper::KeyWord, Core::ListQueue<unsigned int> >::Map

// FUNCTION: 0x0087D280
InputMapper::InputMapper()
    : receiver(0), texts(0), byKeyWithModifiers(MappingList(0)), byKeyWithoutModifiers(MappingList(0)), remapping(0)
{
    BuildKeyNames();
}

void InputMapper::SetReceiver(Messages::MessageReceiver *target)
{
    receiver = target;
}

// FUNCTION: 0x0087D320
InputMapper *InputMapper::Get()
{
    if (g_inputMapper == 0)
    {
        g_inputMapper = new InputMapper();
    }
    return g_inputMapper;
}

// FUNCTION: 0x0087D480
unsigned int InputMapper::AddEntry(const InputWord *word, const InputWord *state, const ECBase::ECString *text,
                                   const bool *flag)
{
    InputWord index;
    BindingMap::Tree *mappings = &byKeyWithModifiers.entries;
    KeyWord key(&word->value, &state->value);
    if (*flag)
    {
        key = KeyWord(&word->StripModifiers(&index)->value, &state->value);
        mappings = &byKeyWithoutModifiers.entries;
    }
    unsigned int count = texts.size();
    index.value = count;
    texts.push_back(Entry(key, *text, *flag));
    (*mappings)[key].push_back(index.value);
    return count;
}

// FUNCTION: 0x0087D5A0
void InputMapper::SetMappingValue(unsigned index, const InputWord *inputWord)
{
    const InputWord &key = *inputWord;
    Entry &entry = *texts.GetOrDefault(index);
    BindingMap::Tree *mappings = &byKeyWithModifiers.entries;
    // MergeEvent receives a copy of the entry state by address.
    KeyWord word = MergeEvent(&key, InputWord(entry.key.state));
    if (entry.ignoreModifiers)
    {
        InputWord stripped;
        word = MergeEvent(key.StripModifiers(&stripped), InputWord(entry.key.state));
        mappings = &byKeyWithoutModifiers.entries;
    }
    if (word != entry.key)
    {
        (*mappings)[entry.key].ListRemoveValue(&index);
        entry.key = word;
        (*mappings)[entry.key].push_back(index);
    }
}

// FUNCTION: 0x0087D690
void InputMapper::Dispatch()
{
    ECBase::ECDynArray<ECInput::Event> events(0);
    Input::DeviceStates::Get()->Poll(&events);
    ECBase::ECDynArray<Messages::Message *> messages(0);
    if (!remapping)
    {
        for (unsigned int i = 0; i < events.size(); ++i)
        {
            KeyWord key = events[i].GetKeyWord();
            if (byKeyWithModifiers.entries.find(key) != byKeyWithModifiers.entries.end())
                CollectMessages(&byKeyWithModifiers.entries[key], &messages);

            KeyWord unmodified = events[i].GetKeyWord().StripModifiers();
            if (byKeyWithoutModifiers.entries.find(unmodified) != byKeyWithoutModifiers.entries.end())
                CollectMessages(&byKeyWithoutModifiers.entries[unmodified], &messages);
        }
        for (unsigned int i = 0; i < messages.size(); ++i)
            Messages::Send(messages[i], receiver);
        messages.DeleteAll(false);
    }
    else
    {
        static RawInputMessage s_rawInputMessage;
        for (unsigned int i = 0; i < events.size(); ++i)
        {
            s_rawInputMessage.inputWord = events[i].GetKeyWord().word.value;
            Messages::Send(&s_rawInputMessage, receiver);
        }
    }
}

// FUNCTION: 0x00AD3CC0 `dynamic initializer for 'DAT_00c3b218''
// FUNCTION: 0x00AD8CF0 `dynamic atexit destructor for 'DAT_00c3b218''
Map<int, LocString> DAT_00c3b218((LocString()));
// FUNCTION: 0x00AD3CF0 `dynamic initializer for 'DAT_00c3b250''
// FUNCTION: 0x00AD8D00 `dynamic atexit destructor for 'DAT_00c3b250''
Map<int, LocString> DAT_00c3b250((LocString()));
// FUNCTION: 0x00AD3D20 `dynamic initializer for 'DAT_00c3b288''
// FUNCTION: 0x00AD8D10 `dynamic atexit destructor for 'DAT_00c3b288''
Map<int, LocString> DAT_00c3b288((LocString()));
// FUNCTION: 0x00AD3D50 `dynamic initializer for 'DAT_00c3b2c0''
// FUNCTION: 0x00AD8D20 `dynamic atexit destructor for 'DAT_00c3b2c0''
Map<int, LocString> DAT_00c3b2c0((LocString()));
