namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        int pad[2];
        unsigned char unk14;
        unsigned char isnil;
    };
    int unk0;
    _Node* head;
    unsigned int size;
    int unkC;
    int unk10;
    void* _Buynode();
    _Tree() {
        head = (_Node*)_Buynode();
        head->isnil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk10 = 0;
    }
    ~_Tree();
};
}

class NamedWStringMap {
public:
    int pad[11];
    NamedWStringMap(void* p);
    ~NamedWStringMap();
};

namespace Online {
class TextTable {
public:
    TextTable(std::wstring s);
    ~TextTable();
    int pad[11];
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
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
    NamedWStringMap nameMap;
    std::_Tree treeA;
    std::_Tree treeB;
    std::vector<unsigned int> unk58;
    std::vector<unsigned int> unk68;
    int pad78[2];
    Online::TextTable unk80;
    std::vector<std::wstring> unkAC;
    std::vector<std::wstring> unkBC;
    std::vector<std::wstring> unkCC;
    std::vector<unsigned int> unkDC;
    unsigned char unkEC;
    unsigned char unkED;
    unsigned char unkEE;
    unsigned char padEF;
    int unkF0;
    int unkF4;
    std::wstring unkF8;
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
Console::Console::Console() : nameMap(0), unk58(0), unk68(0), unk80(std::wstring()), unkAC(0), unkBC(0), unkCC(0), unkDC(0), unk118(true, 0)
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





