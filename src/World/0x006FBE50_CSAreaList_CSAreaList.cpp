// A by-value resource reference has a user-defined copy constructor.
// Keeping that declaration prevents VC8 from making a /GS buffer copy here.
class CResRef {
public:
    char unk0[65];
    CResRef(const CResRef&);
};
namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template <class T>
struct vector {
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

class CResGFF {
public:
    virtual ~CResGFF();
};

class CResLST : public CResGFF {
public:
    CResLST(const CResRef& name);
    int pad0[0x2C];
};

class CSAreaList : public CResLST {
public:
    struct Entry {
        unsigned id;
        int pad[17];
    };

    CSAreaList(CResRef name);
    virtual ~CSAreaList();
    std::vector<Entry> entries;
    int updateCursor;
    int buildCursor;
    std::vector<std::wstring> prcScripts;
    bool prcScriptsRan;
};

// FUNCTION: 0x006FBE50
CSAreaList::CSAreaList(CResRef name)
    : CResLST(name),
      entries(0),
      updateCursor(0),
      buildCursor(0),
      prcScripts(0),
      prcScriptsRan(false)
{
}
