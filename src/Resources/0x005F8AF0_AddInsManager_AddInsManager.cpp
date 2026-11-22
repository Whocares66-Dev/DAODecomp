// Candidate for 0x005F8AF0 AddInsManager::~AddInsManager.

#include "AddInRecord.h"  // verified class header (tools/adopt.py)
struct AddInXmlEntry {
    int pad[4];
    ~AddInXmlEntry();
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    std::vector<AddInRecord> records10;
    std::vector<AddInXmlEntry> entries20;
    AddInXmlEntry entry30;
    ~AddInsManager();
};

// FUNCTION: 0x005F8AF0
AddInsManager::~AddInsManager()
{
}
