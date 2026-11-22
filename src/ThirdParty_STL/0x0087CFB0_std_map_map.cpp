// best attempt, score 4 (0 = match), GPT-6.2 Astra (Codex): NAME: 0x004C5C60 std::list<?>::list cannot be right because its 31 bytes exactly match Core::ListQueue<InputMapper::Entry*>::ListQueue(T), which constructs a real VC8 list and stores the fallback pointer at +0xC, beyond sizeof(std::list<T>). All 151 target bytes match, score 4 for this single name at relocation +0x62. structs.csv identifies the 36-byte Map<K,V> and the queue at +0x14. Plain KeyWord initialization reordered the +0x58 store. Constraining the state store locally reproduced the original order. Correct the callee name and recheck the saved candidate.
#include <list>
#include <map>
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)

namespace InputMapper {
struct Entry;

inline KeyWord::KeyWord(const unsigned int* first, const unsigned int* second)
    : word(*first) {
    // Preserve the ordering of the fallback key's state store.
    static_cast<volatile unsigned int&>(state) = *second;
}

inline bool operator<(const KeyWord& left, const KeyWord& right) {
    return left.operator<(&right.word) != 0;
}
}

static const unsigned int defaultKeyWord = 0;

// The queue stores its fallback element immediately after the VC8 list.
namespace Core {
template<class T>
class ListQueue {
    std::list<T> entries;
    T defaultValue;

public:
    explicit ListQueue(T value = T());
    ListQueue& operator=(const ListQueue& other);
};

template<class T>
ListQueue<T>::ListQueue(T value) : defaultValue(value) {}

template<class T>
ListQueue<T>& ListQueue<T>::operator=(const ListQueue& other) {
    entries = other.entries;
    defaultValue = other.defaultValue;
    return *this;
}
}

// InputMapper constructs two of these 36-byte maps, each with a fallback key and queue.
template<class K, class V>
class Map {
    std::map<K, V> map;
    K defaultKey;
    V defaultValue;

public:
    explicit Map(V value) : defaultKey(&defaultKeyWord, &defaultKeyWord) {
        defaultValue = value;
    }
};

// FUNCTION: 0x0087CFB0 Map<InputMapper::KeyWord,Core::ListQueue<InputMapper::Entry*> >::Map
template class Map<InputMapper::KeyWord, Core::ListQueue<InputMapper::Entry*> >;

