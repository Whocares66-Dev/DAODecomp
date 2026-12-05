#pragma once
// sizeof 0x60 (structs.csv).
#include <stddef.h>
#include <vector>
#include <map>
#include "ECBase/ECString.h"
#include "LocString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "Core/ListQueue.h"

namespace Messages
{
class Message;
class MessageReceiver;
} // namespace Messages
namespace ECInput
{
struct Event;
}
template <class T> class WStringMap;

class InputMapper
{
  public:
    class KeyWord
    {
      public:
        struct StateWord
        {
            __forceinline StateWord() : value(0)
            {
            }
            __forceinline StateWord(unsigned int v) : value(v)
            {
            }
            __forceinline StateWord &operator=(unsigned int v)
            {
                value = v;
                return *this;
            }
            __forceinline operator unsigned int &()
            {
                return value;
            }
            __forceinline operator unsigned int() const
            {
                return value;
            }
            unsigned int value;
        };
        KeyWord() : word(0), state(0)
        {
        }
        KeyWord(const unsigned int *first, const unsigned int *second);
        KeyWord StripModifiers();                   // 0x008807B0
        bool operator<(const KeyWord &other) const; // 0x00880BE0
        int operator==(const unsigned int *other) const;
        bool operator!=(const unsigned int *other);
        unsigned int word; // +0x0
        StateWord state;   // +0x4
    };
    // One mapping: the key word and state it answers to, its message text, and
    // whether modifiers are ignored. 0x28 bytes (constructor 0x0087B630). The
    // text is the engine's string (copied through 0x004C2510).
    class Entry
    {
      public:
        Entry(unsigned int w, unsigned int s, ECBase::ECString t, bool ignore);
        // as the dynamic array's filler element (ECDynArray<Entry>(count) 0x0087C840): the flag is left unset
        Entry() : word(0), state(0), text(L"")
        {
        }
        unsigned int word;
        unsigned int state;
        ECBase::ECString text;
        bool ignoreModifiers;
    };
    typedef Core::ListQueue<unsigned int> MappingList;
    typedef Map<KeyWord, MappingList> BindingMap;

    InputMapper();                                                                                      // 0x0087D280
    static void BuildKeyNames();                                                                        // 0x00882680
    static WStringMap<unsigned int> s_keyCodesByName;                                                   // 0x00C3B7D4
    static InputMapper *Get();                                                                          // 0x0087D320
    unsigned int AddEntry(unsigned int *word, unsigned int *state, ECBase::ECString *text, bool *flag); // 0x0087D480
    void CollectMessages(ECBase::ECList<unsigned int> *entries,
                         std::vector<Messages::Message *> *out); // 0x0087C950
    void Dispatch();                                             // 0x0087D690
    static KeyWord __cdecl MergeEvent(const unsigned *keyWord,
                                      const unsigned *volatile event); // 0x008807E0
    int IsKeyValidForEntry(unsigned index, unsigned *key);             // 0x0087B970
    void SetReceiver(Messages::MessageReceiver *target);               // folded setter of +0x0 (0x00867F40)
    void SetMappingValue(unsigned int index,
                         const void *key); // 0x0087D5A0 (key: InputWord)

    Messages::MessageReceiver *receiver; // +0x0
    ECBase::ECDynArray<Entry> texts;     // +0x4 std::vector<Entry>
    BindingMap byKeyWithModifiers;       // +0x14
    BindingMap byKeyWithoutModifiers;    // +0x38
    unsigned char remapping;             // +0x5C
    unsigned char unk5D;                 // +0x5D
    char pad5E[2];

  private:
    void DispatchMapped(ECBase::ECDynArray<ECInput::Event> &events, ECBase::ECDynArray<Messages::Message *> &messages);
};
// The four key text tables (0x00C3B654, +0x38, +0x70, +0xA8) are Map<int, LocString>s.
typedef char InputMapper_KeyTextMap_size[sizeof(Map<int, LocString>) == 0x38 ? 1 : -1];
typedef char InputMapper_size[sizeof(InputMapper) == 0x60 ? 1 : -1];
typedef char InputMapper_remap[offsetof(InputMapper, remapping) == 0x5C ? 1 : -1];
