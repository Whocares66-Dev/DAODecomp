#pragma once
// InputNames: the table that gives each input word a name, a function-static
// singleton (InputNames::Get::s_instance, 0x00C3B5F8, built on first Get
// 0x00882350 with atexit 0x00AD8E80). Size 0x58: the constructor 0x00882280
// builds the first table in place (ecx = this, 0x00882160) and the second at
// this+0x2C (0x00882200), 0x2C bytes each, and the singleton's init guard is
// the dword at 0x00C3B650 = 0x00C3B5F8 + 0x58. Non-virtual, no RTTI. Destructor
// 0x008822F0: ~WordByName on this+0x2C (0x00461370), then ~NameByWord on this,
// which is Online::TextTable's destructor (0x00843F00: the +0x10 string, then the tree).
#include <map>
#include <stddef.h>
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include "InputWord.h"

class InputNames
{
  public:
    // The mapped word: 4 bytes, zeroed by its default constructor. Used as both
    // the key of byWord (zeroing +0xC in constructor 0x00882160) and the value
    // of byName (WStringMap<Word>: constructor 0x00882200 zeroes the default
    // value at +0x28 before assigning the argument, and InputNames::InputNames
    // 0x00882280 passes a zeroed temporary).
    struct Word
    {
        __forceinline Word() : value(0)
        {
        }
        __forceinline bool operator<(const Word &other) const
        {
            return value < other.value;
        }
        unsigned int value;
    };
    // word -> name (0x2C bytes: tree +0x0, default key Word +0xC, default
    // value ECString +0x10). Direct members (not inheriting Online::TextTable)
    // emit the exact 3-state EH table at 0x00B98F58/0x00B98F70 (state 2 unwinds
    // text at +0x10 to state 1); its destructor folds with
    // Online::TextTable::~TextTable 0x00843F00.
    template <class K> class TextTable
    {
      public:
        typedef std::map<K, ECBase::ECString> WordTree;
        TextTable(ECBase::ECString text); // 0x00882160 (for K = Word)
        WordTree entries;                 // +0x00
        K key;                            // +0x0C
        ECBase::ECString text;            // +0x10
    };
    typedef TextTable<Word> NameByWord;
    // name -> word: the engine's WStringMap with a 4-byte value (0x2C bytes: tree
    // +0x0, key string +0xC, the default value +0x28). Constructor 0x00882200
    // (ret 4, the default word as its argument); destructor
    // WStringMap<?>::~WStringMap 0x00461370. Register 0x00882010 stores *slot =
    // *word, WordOf 0x008820F0 reads it.
    typedef WStringMap<Word> WordByName;

    InputNames();                               // 0x00882280
    ~InputNames();                              // 0x008822F0
    static InputNames *Get();                   // 0x00882350
    bool HasName(const ECBase::ECString &name); // 0x00881AA0: find(name) != end()
    void Register(const InputWord *word,
                  const ECBase::ECString &name);       // 0x00882010
    ECBase::ECString NameOf(const InputWord *word); // 0x00882070 ("---<ERROR - Unregistered
                                                       // value >---" when absent)
    InputWord *WordOf(InputWord *out,
                         const ECBase::ECString &name); // 0x008820F0 (0 when absent)

    NameByWord byWord; // +0x0
    WordByName byName; // +0x2C
};
typedef char InputNames_NameByWord_size[sizeof(InputNames::NameByWord) == 0x2C ? 1 : -1];
typedef char InputNames_size[sizeof(InputNames) == 0x58 ? 1 : -1];
typedef char InputNames_off_byName[offsetof(InputNames, byName) == 0x2C ? 1 : -1];
