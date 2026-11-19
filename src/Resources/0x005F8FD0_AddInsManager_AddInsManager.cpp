// Candidate for 0x005F8FD0 AddInsManager::AddInsManager.

#include <windows.h>

namespace std {
template<class T> struct vector {
    int unk0, unk4, unk8;
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector();
};
}

struct AddInRecord {
    int pad[4];
};

struct AddInXmlEntry {
    int pad[4];
    AddInXmlEntry();
    ~AddInXmlEntry();
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    int pad0[1];
    std::vector<AddInRecord> records10;
    int pad1[1];
    std::vector<AddInXmlEntry> entries20;
    int pad2[1];
    AddInXmlEntry entry30;
    int pad3[(0x2F4 - 0x40) / 4];
    char unk2F4;
    bool unk2F5;
    HANDLE unk2F8;
    AddInsManager();
};

// FUNCTION: 0x005F8FD0
AddInsManager::AddInsManager()
{
    unk2F4 = 0;
    unk2F5 = 0;
    unk2F8 = 0;
    unk2F8 = CreateMutexW(0, 0, L"DragonAgeAddInsXML");
}
