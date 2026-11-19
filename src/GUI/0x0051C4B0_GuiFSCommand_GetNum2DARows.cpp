namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetNumRows();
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

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

struct FSReturnValue {
    int type;
    int unk4;
    double value;
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void GetNum2DARows(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x0051C4B0
void GuiFSCommand::GetNum2DARows(GuiMovie* movie, const char* name)
{
    std::wstring key(name);
    GdaStore* store = g_rules->gdaStore;
    int count = 0;
    unsigned int tableId = ((ScriptBackend*)&key)->ForScript_StringToInt();
    C2DASource* table = store->FindTable(tableId);
    if (table) {
        count = table->GetNumRows();
    }
    FSReturnValue ret;
    ret.value = (double)count;
    ret.type = 3;
    movie->SetFSCommandReturnValue((int)&ret);
}
