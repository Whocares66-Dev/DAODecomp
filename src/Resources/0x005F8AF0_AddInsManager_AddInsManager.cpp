// Candidate for 0x005F8AF0 AddInsManager::~AddInsManager.

namespace std {
template<class T> struct vector {
    int unk0, unk4, unk8;
    void _Tidy() throw();
    ~vector();
};
}

struct AddInRecord {
    int pad[4];
};

struct AddInXmlEntry {
    int pad[4];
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
    ~AddInsManager();
};

// FUNCTION: 0x005F8AF0
AddInsManager::~AddInsManager()
{
}
