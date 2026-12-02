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
#include "Online/TextTable.h"

class InputNames
{
  public:
    // word -> name (0x2C bytes). Constructor 0x00882160 (ecx = this, one ECString
    // argument by value, ret 4): the tree head (0x005FE920: head->isNil 0x2D = 1,
    // head links to itself, size +0x8 = 0), +0xC = 0, the string at +0x10
    // default- constructed (0x004C0D90) and assigned the argument (0x004C2AB0).
    // Register 0x00882010 stores into the tree (operator[] of an unsigned key,
    // mapped string assigned by 0x004C2AB0), NameOf 0x00882070 reads it.
    // Its destructor is Online::TextTable's (0x00843F00: text at +0x10, then the tree).
    class NameByWord : public Online::TextTable
    {
      public:
        NameByWord(ECBase::ECString text); // 0x00882160
        // This table's keys are words (unsigned); the shared Online::TextTable tree is keyed by int.
        typedef std::map<unsigned int, ECBase::ECString> WordTree;
        WordTree &Entries()
        {
            return reinterpret_cast<WordTree &>(entries);
        }
    };
    // The mapped word: 4 bytes, zeroed by its default constructor. The
    // constructor 0x00882200 stores 0 to the default value at +0x28 before
    // assigning the argument, and InputNames' constructor 0x00882280 passes a
    // zeroed temporary.
    struct Word
    {
        __forceinline Word() : value(0)
        {
        }
        unsigned int value;
    };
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
    void Register(const unsigned int *word,
                  const ECBase::ECString &name);       // 0x00882010
    ECBase::ECString NameOf(const unsigned int *word); // 0x00882070 ("---<ERROR - Unregistered
                                                       // value >---" when absent)
    unsigned int *WordOf(unsigned int *out,
                         const ECBase::ECString &name); // 0x008820F0 (0 when absent)

    NameByWord byWord; // +0x0
    WordByName byName; // +0x2C
};
typedef char InputNames_NameByWord_size[sizeof(InputNames::NameByWord) == 0x2C ? 1 : -1];
typedef char InputNames_size[sizeof(InputNames) == 0x58 ? 1 : -1];
typedef char InputNames_off_byName[offsetof(InputNames, byName) == 0x2C ? 1 : -1];
