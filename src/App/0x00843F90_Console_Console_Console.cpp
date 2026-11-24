#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
#include "Map.h"

namespace Online {
// Online::TextTable has no header of its own yet: what the console needs of it (also in Input/InputNameTable.h).
class TextTable {
public:
    TextTable(ECBase::ECString s);
    ~TextTable();
    int pad[11];
};
}

namespace Multithreading {

}

namespace Console {
class IConsole { public: virtual ~IConsole(); };
class Console : public IConsole {
public:
    virtual bool BindKey(unsigned short key, void* command);
    virtual bool UnbindKey(unsigned short key);
    virtual void* OnCharacter(unsigned short ch);
    virtual void ExecuteCommand();
    virtual void ExecuteStream();
    virtual void NavigateHistory();
    virtual void* GetMatchingNames(void* prefix);
    virtual int GetLineHeight();
    virtual void SetViewportHeight(int height);
    virtual void SetDisabled(bool disabled);
    virtual void AddMessage();
    virtual void PrintAt();
    virtual void vfunction14(int value);
    WStringMap<void*> nameMap;
    Map<unsigned int, int> treeA;
    Map<unsigned int, int> treeB;
    ECBase::ECDynArray<unsigned int> unk58;
    ECBase::ECDynArray<unsigned int> unk68;
    int pad78[2];
    Online::TextTable unk80;
    ECBase::ECDynArray<ECBase::ECString> unkAC;
    ECBase::ECDynArray<ECBase::ECString> unkBC;
    ECBase::ECDynArray<ECBase::ECString> unkCC;
    ECBase::ECDynArray<unsigned int> unkDC;
    unsigned char unkEC;
    unsigned char unkED;
    unsigned char unkEE;
    unsigned char padEF;
    int unkF0;
    int unkF4;
    ECBase::ECString unkF8;
    int unk114;
    Multithreading::Mutex unk118;
    unsigned char unk138;
    unsigned char pad139[3];
    int unk13C;
    unsigned char unk140;
    Console();
};
}

// FUNCTION: 0x00843F90
Console::Console::Console() : nameMap(0), unk58(0), unk68(0), unk80(ECBase::ECString()), unkAC(0), unkBC(0), unkCC(0), unkDC(0), unk118(true, 0)
{
    unkEC = 0;
    unkEE = 0;
    unkED = 0;
    unkF0 = 0;
    unkF4 = 0;
    unk138 = 0;
    unk114 = 0;
    unk13C = 0;
    unk140 = 0;
}





