// The original translation unit of the object 0x0087B970..0x0087D9E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "InputMapper.h"
#include "MapWithDescriptor.h"
#include "InputWord.h"
#include "InputCode.h"
#include "Input/DeviceStates.h"
#include "MessageRegistry.h"
#include "RawInputMessage.h"
#include "InputNames.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "LocString.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include "InputModes.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

InputMapper *g_inputMapper;

// Out-of-line instances used by the executable.
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &);

template __declspec(noinline) void std::vector<InputMapper::Entry>::push_back(const InputMapper::Entry &);

template <> ECBase::ECDynArray<InputMapper::Entry>::ECDynArray(unsigned int);

template __declspec(noinline) InputMapper::MappingList &InputMapper::MappingList::operator=(
    const InputMapper::MappingList &);

template __declspec(noinline) Map<InputMapper::KeyWord, InputMapper::MappingList>::Map(InputMapper::MappingList);

template __declspec(noinline) __declspec(noalias) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor);

namespace Messages
{
Message *__cdecl FromBindingText(const ECBase::ECString &text);

}

static __forceinline const unsigned int *KeyWordPtr(const InputMapper::KeyWord &kw)
{
    return &kw.word;
}

#include "ECInput/Event.h"
#include "Messages/Message.h"

// FUNCTION: 0x0087B970
int InputMapper::IsKeyValidForEntry(unsigned index, unsigned *key)
{
    Entry &entry = *texts.GetOrDefault(index);
    if (*key != 0)
    {
        unsigned state = entry.state;
        KeyWord empty;
        if (!(empty != KeyWordPtr(MergeEvent(key, &state))))
            return 0;
    }
    return 1;
}

// Defined here, away from its callers in InputMapper.cpp, which only declare it.
// NONMATCHING: 5 bytes differ; the unwind-state store of the filler element is scheduled before the word store, the exe stores it after
// FUNCTION: 0x0087C840
template <> ECBase::ECDynArray<InputMapper::Entry>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

// Defined here (away from InputMapper.cpp's noinline std::vector<Messages::Message *>::_Tidy)
// so it matches the folded ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll (0x004AC7F0) byte-for-byte.
template <> inline __declspec(noinline) void ECBase::ECDynArray<Messages::Message *>::DeleteAll(bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<Messages::Message *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

static __forceinline unsigned int &CurrentIndex(ECBase::ECList<unsigned int> *list,
                                                const ECBase::ECList<unsigned int>::Cursor *__restrict cursor)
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
        ECBase::ECString text(texts.GetOrDefault(CurrentIndex(entries, &it))->text);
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
unsigned int InputMapper::AddEntry(unsigned int *word, unsigned int *state, ECBase::ECString *text, bool *flag)
{
    unsigned int index;
    BindingMap::Tree *mappings = &byKeyWithModifiers.entries;
    KeyWord key(word, state);
    if (*flag)
    {
        key = KeyWord(reinterpret_cast<InputWord *>(word)->StripModifiers(&index), state);
        mappings = &byKeyWithoutModifiers.entries;
    }
    unsigned int count = texts.size();
    index = count;
    texts.push_back(Entry(key.word, key.state, *text, *flag));
    (*mappings)[key].push_back(index);
    return count;
}

static __forceinline InputMapper::Entry &FindMappingEntry(ECBase::ECDynArray<InputMapper::Entry> &entries,
                                                          const unsigned &index)
{
    if (entries.RawFirst())
    {
        unsigned i = index;
        if (i < entries.InlineSize())
            return entries.CheckedAt(i);
    }
    return ECBase::ECDynArray<InputMapper::Entry>::s_default;
}

// FUNCTION: 0x0087D5A0
void InputMapper::SetMappingValue(unsigned index, const void *inputWord)
{
    const InputWord &key = *static_cast<const InputWord *>(inputWord);
    _ReadWriteBarrier();
    Entry &entry = FindMappingEntry(texts, index);
    BindingMap::Tree *mappings = &byKeyWithModifiers.entries;
    // MergeEvent receives a copy of the entry state by address.
    KeyWord word = MergeEvent(&key.value, &static_cast<const unsigned &>(static_cast<int>(entry.state)));
    if (entry.ignoreModifiers)
    {
        unsigned stripped;
        word = MergeEvent(key.StripModifiers(&stripped), &static_cast<const unsigned &>(static_cast<int>(entry.state)));
        mappings = &byKeyWithoutModifiers.entries;
    }
    if (word != &entry.word)
    {
        (*mappings)[*reinterpret_cast<KeyWord *>(&entry)].ListRemoveValue(&index);
        entry.word = word.word;
        entry.state = word.state;
        (*mappings)[*reinterpret_cast<KeyWord *>(&entry)].push_back(index);
    }
}

__forceinline void InputMapper::DispatchMapped(ECBase::ECDynArray<ECInput::Event> &events,
                                               ECBase::ECDynArray<Messages::Message *> &messages)
{
    for (unsigned int i = 0; i < events.size(); ++i)
    {
        KeyWord key = events.GetOrDefault(i)->GetKeyWord();
        if (byKeyWithModifiers.entries.find(key) != byKeyWithModifiers.entries.end())
            CollectMessages(&byKeyWithModifiers.entries[key], &messages);

        KeyWord unmodified = events.GetOrDefault(i)->GetKeyWord().StripModifiers();
        if (byKeyWithoutModifiers.entries.find(unmodified) != byKeyWithoutModifiers.entries.end())
            CollectMessages(&byKeyWithoutModifiers.entries[unmodified], &messages);
    }
    for (unsigned int i = 0; i < messages.size(); ++i)
        Messages::Send(messages[i], receiver);
    messages.DeleteAll(false);
}

// FUNCTION: 0x0087D690
void InputMapper::Dispatch()
{
    ECBase::ECDynArray<ECInput::Event> events(0);
    static_cast<Input::DeviceStates *>(Input::DeviceStates::Get())->Poll(&events);
    ECBase::ECDynArray<Messages::Message *> messages(0);
    if (!remapping)
    {
        DispatchMapped(events, messages);
    }
    else
    {
        static RawInputMessage s_rawInputMessage;
        for (unsigned int i = 0; i < events.size(); ++i)
        {
            s_rawInputMessage.inputWord = events.GetOrDefault(i)->GetKeyWord().word;
            Messages::Send(&s_rawInputMessage, receiver);
        }
    }
}

// FUNCTION: 0x00AD3CC0 `dynamic initializer for 'DAT_00c3b218''
// FUNCTION: 0x00AD8CF0 `dynamic atexit destructor for 'DAT_00c3b218''
MapWithDescriptor DAT_00c3b218((LocString()));
// FUNCTION: 0x00AD3CF0 `dynamic initializer for 'DAT_00c3b250''
// FUNCTION: 0x00AD8D00 `dynamic atexit destructor for 'DAT_00c3b250''
MapWithDescriptor DAT_00c3b250((LocString()));
// FUNCTION: 0x00AD3D20 `dynamic initializer for 'DAT_00c3b288''
// FUNCTION: 0x00AD8D10 `dynamic atexit destructor for 'DAT_00c3b288''
MapWithDescriptor DAT_00c3b288((LocString()));
// FUNCTION: 0x00AD3D50 `dynamic initializer for 'DAT_00c3b2c0''
// FUNCTION: 0x00AD8D20 `dynamic atexit destructor for 'DAT_00c3b2c0''
MapWithDescriptor DAT_00c3b2c0((LocString()));
