// Candidate for 0x007AAAD0 CombatAnimPicker::~CombatAnimPicker.

class ECMemory {
public:
    static void operator_delete(void* p);
};

class CombatAnimTable {
public:
    ~CombatAnimTable();
    int pad[0x50 / 4];
};

class CombatAnimPickerTemp {
public:
    ~CombatAnimPickerTemp() {}
    int a;
    int b;
};

class CombatAnimPickerMap {
public:
    void FUN_007A7EC0(CombatAnimPickerTemp* a, void* b, int c, void* d, void* e);
    int unk0;
    void* head;
    int size;
};

class CombatAnimPicker : public CombatAnimTable {
public:
    ~CombatAnimPicker();
    CombatAnimPickerMap lastPickByAttacker;
};

// FUNCTION: 0x007AAAD0
CombatAnimPicker::~CombatAnimPicker()
{
    CombatAnimPickerMap* m = &lastPickByAttacker;
    void* h = m->head;
    int first = *(int*)h;
    CombatAnimPickerTemp t;
    m->FUN_007A7EC0(&t, m, first, m, h);
    void* old = m->head;
    ECMemory::operator_delete(old);
    m->head = 0;
    m->size = 0;
}
