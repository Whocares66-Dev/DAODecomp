// Candidate for 0x00628E10 Notifications::ForScript_ShowSpecUnlockedNotification.

namespace std {
class wstring {
public:
    int allocator;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
};
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    std::wstring* GetText();
    int pad[2];
    std::wstring text;
    int padEnd;
    ~LocString() {}
};

class C2DASource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void GetStringByRowId(unsigned int rowId, unsigned int key, std::wstring* out);
    virtual void vf9();
    virtual bool GetIntByRowId(unsigned int rowId, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class AlertIntPart {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(int v);
};

class AlertStrPart {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(std::wstring* s);
};

class Alert {
public:
    Alert();
    int pad0[0x58 / 4];
    AlertIntPart part58;
    int pad1[(0x100 - 0x5c) / 4];
    AlertStrPart part100;
    int pad2[(0x128 - 0x104) / 4];
    AlertStrPart part128;
    int pad3[(0x180 - 0x12c) / 4];
};

class Stub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    std::vector<Alert*>* GetAddress_0xC();
};

class Notifications {
public:
    int pad0[0x84 / 4];
    Stub stub84;
    void ForScript_ShowSpecUnlockedNotification(unsigned int rowId);
    __forceinline void Setup(Alert* __restrict a, Alert* entry, unsigned int rowId);
};

void Notifications::Setup(Alert* __restrict a, Alert* entry, unsigned int rowId)
{
    a->part58.vf21(0xb);
    C2DASource* table = g_rules->gdaStore->FindTable(3);
    std::wstring title;
    std::wstring text;
    int padEnd;
    if (table != 0) {
        int value = 0;
        if (table->GetIntByRowId(rowId, 0x3273f70d, &value)) {
            LocString loc(value);
            title = *loc.GetText();
        }
        table->GetStringByRowId(rowId, 0xbcddb871, &text);
    }
    a->part100.vf21(&title);
    a->part128.vf21(&text);
    std::vector<Alert*>* v = stub84.GetAddress_0xC();
    v->push_back(entry);
    stub84.vf9();
}


// FUNCTION: 0x00628E10
void Notifications::ForScript_ShowSpecUnlockedNotification(unsigned int rowId) {
    Alert* a = new Alert();
    Setup(a, a, rowId);
}


