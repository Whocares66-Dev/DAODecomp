#pragma once
// sizeof 0x60 (structs.csv).
#include <stddef.h>
#include <vector>
#include <map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "Core/ListQueue.h"

class LocString;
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
        KeyWord() : word(0), state(0)
        {
        }
        KeyWord(const unsigned int *first, const unsigned int *second);
        void *StripModifiers(void *out);
        KeyWord StripModifiers();                       // 0x008807B0
        int operator<(const unsigned int *other) const; // 0x00880BE0
        __forceinline bool operator<(const KeyWord &other) const
        {
            return static_cast<unsigned char>(operator<(&other.word)) != 0;
        }
        int operator==(const unsigned int *other) const;
        bool operator==(const unsigned int *other);
        bool operator!=(const unsigned int *other);
        unsigned int word;  // +0x0
        unsigned int state; // +0x4
    };
    // One mapping: the key word and state it answers to, its message text, and
    // whether modifiers are ignored. 0x28 bytes (constructor 0x0087B630). The
    // text is the engine's string (copied through 0x004C2510).
    class Entry
    {
      public:
        Entry(unsigned int w, unsigned int s, ECBase::ECString t, bool ignore);
        unsigned int word;
        unsigned int state;
        ECBase::ECString text;
        bool ignoreModifiers;
    };
    // The value of the key table: 0x28 bytes, no virtual functions. Add
    // 0x00881C70 copies a byte at +0, a dword at +4, the string at +8
    // (0x004C2510) and the bytes at +0x24..+0x26 into a map node (the node's pair
    // is key at +0xC, this value at +0x10: Get returns node+0x10; the node's
    // isNil byte is at +0x39).
    struct KeyRecord
    {
        unsigned char resolved;  // +0x00
        unsigned int stringId;   // +0x04
        ECBase::ECString name;   // +0x08
        unsigned char tlkFlag;   // +0x24
        unsigned char hasText;   // +0x25
        unsigned char isLiteral; // +0x26
                                 // +0x27: padding
    };
    // The engine's Map<int, KeyRecord> (Map.h; the library names its tree's find
    // std::map<int,InputMapper::KeyRecord>::find 0x00880F10): Get returns the
    // default at +0x10 when the code is absent, and the four tables are 0x38
    // bytes apart. Instances are statics filled by one long initialiser
    // (0x00882780..0x0088E471 calls Add ~200 times with ecx = 0x00C3B654); the
    // globals 0x00C3B654, 0x00C3B6C4, 0x00C3B6FC, 0x00C3B7AC are its callers'
    // tables.
    class KeyRecordMap : public Map<int, KeyRecord>
    {
      public:
        KeyRecord *Get(const int *code); // 0x00880FF0, ret 4: find(*code)'s value
                                         // or the default
        bool Add(const int &code,
                 const KeyRecord &record); // 0x00881C70, ret 8: insert(pair(code,
                                           // record)).second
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
    void SetReceiver(Messages::MessageReceiver *target); // folded setter of +0x0 (0x00867F40)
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
typedef char InputMapper_KeyRecordMap_size[sizeof(InputMapper::KeyRecordMap) == 0x38 ? 1 : -1];
typedef char InputMapper_size[sizeof(InputMapper) == 0x60 ? 1 : -1];
typedef char InputMapper_remap[offsetof(InputMapper, remapping) == 0x5C ? 1 : -1];
