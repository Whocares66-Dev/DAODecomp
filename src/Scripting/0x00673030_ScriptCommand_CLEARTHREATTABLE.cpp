#include <windows.h>

struct ThreatEntry {
    int id;
    float a;
    float b;
    ThreatEntry() : id(-1), a(0.0f), b(0.0f) {}
};

namespace std {
template <class T>
struct vector {
    void resize(unsigned int n, T v);
    void _Tidy() throw();
    ~vector() throw();
};
}

class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    void Resize(int n);
    ~ThreatTable();
};

struct ThreatHolder {
    int pad0[3];
    ThreatTable table;
};

class Creature {
public:
    char pad0[0xc60];
    ThreatHolder* threat;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLEARTHREATTABLE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00673030
int ScriptCommand::CLEARTHREATTABLE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    Creature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->threat->table.Resize(0);
    return 0;
}
