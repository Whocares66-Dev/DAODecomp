namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& o);
    wchar_t pad[14];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    std::wstring* GetText();
    LocString* AssignText(const wchar_t* text);
    int pad[10];
    __forceinline ~LocString() { ((std::wstring*)(pad + 2))->~wstring(); }
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void GetStringByRowId(unsigned int row, unsigned int col, std::wstring* out);
    virtual void vf24();
    virtual void GetIntByRowId(unsigned int row, unsigned int col, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;

std::wstring ConcatWString(const wchar_t* fmt, const std::wstring& arg);

class TlkAttribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    LocString* GetAddress_0xC();
    int pad[(0x34 - 4) / 4];
};

class CCPlaceable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual short GetAction(unsigned int param_1);
    char pad0[0x488 - 4];
    TlkAttribute primaryAction;
    TlkAttribute secondaryAction;
    void RefreshActionLabels(bool enabled);
};

// FUNCTION: 0x0074C760
void CCPlaceable::RefreshActionLabels(bool enabled)
{
    if (g_rules != 0) {
    std::wstring primaryText(L"");
    int labelA = 0;
    std::wstring secondaryText(L"");
    int labelB = 0;
    unsigned short uVar1 = (unsigned short)GetAction(0);
    unsigned short uVar2 = (unsigned short)GetAction(1);
    if (uVar1 != 0) {

        g_rules->GetInt(100, uVar1, enabled ? 0x406341be : 0x7dfddc63, &labelA);
        if (labelA != 0) {
            primaryText = *LocString(labelA).GetText();
        } else {
            C2DASource* t = g_rules->gdaStore->FindTable(100);
            t->GetStringByRowId(uVar1, enabled ? 0xb49ca166 : 0xd528bdc9, &primaryText);
            primaryText = ConcatWString(L"?", primaryText);
        }
    }
    if (uVar2 != 0) {
        C2DASource* t = g_rules->gdaStore->FindTable(100);
        t->GetIntByRowId(uVar2, 0x406341be, &labelB);
        if (labelB != 0) {
            secondaryText = *LocString(labelB).GetText();
        } else {
            C2DASource* t2 = g_rules->gdaStore->FindTable(100);
            t2->GetStringByRowId(uVar2, 0xb49ca166, &secondaryText);
            secondaryText = ConcatWString(L"?", secondaryText);
        }
    }
    primaryAction.GetAddress_0xC()->AssignText((const wchar_t*)&primaryText);
    primaryAction.NotifyObservers();
    secondaryAction.GetAddress_0xC()->AssignText((const wchar_t*)&secondaryText);
    secondaryAction.NotifyObservers();
    }
}
