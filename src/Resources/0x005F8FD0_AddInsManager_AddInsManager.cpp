// Candidate for 0x005F8FD0 AddInsManager::AddInsManager.

#include <windows.h>
#include "AddInRecord.h"  // verified class header (tools/adopt.py)

struct AddInXmlEntry {
    int pad[4];
    AddInXmlEntry();
    ~AddInXmlEntry();
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    std::vector<AddInRecord> records10;
    std::vector<AddInXmlEntry> entries20;
    AddInXmlEntry entry30;
    int pad3[(0x2F4 - 0x40) / 4];
    char unk2F4;
    bool unk2F5;
    HANDLE unk2F8;
    AddInsManager();
};

// FUNCTION: 0x005F8FD0
AddInsManager::AddInsManager() : records0(0), records10(0), entries20(0)
{
    unk2F4 = 0;
    unk2F5 = 0;
    unk2F8 = 0;
    unk2F8 = CreateMutexW(0, 0, L"DragonAgeAddInsXML");
}
