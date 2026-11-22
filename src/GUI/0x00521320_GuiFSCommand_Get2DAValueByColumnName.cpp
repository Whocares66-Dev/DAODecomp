namespace std {
class ios_base {
public:
    void clear(int state, bool reraise);
    ~ios_base();
    int pad[0xa];
    int state;
    int tail;
};

class wvirtual : virtual public ios_base {};
class wprefix {
public:
    int vb;
};

template<class T> class char_traits;
template<class T, class Traits> class basic_istream {
public:
    int vb;
    basic_istream& operator>>(int& value);
    basic_istream& operator>>(unsigned int& value);
};

class wostream {
public:
    int vb;
};

typedef basic_istream<wchar_t, char_traits<wchar_t> > wistream;
class wstringstream : public wistream, public wprefix, public wostream {
public:
    int sb[0x13];
    ios_base ios;
    wstringstream();
    ~wstringstream();
};

wostream& operator<<(wostream& os, const char* text);

class wstring {
public:
    wstring();
    ~wstring();
    void FUN_004C4BE0(wstringstream&);
    char proxy[4];
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned size;
    unsigned capacity;
};
}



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
    virtual void GetStringByRowId(int rowId, int col, std::wstring* out);
    virtual void GetFloatByRowId(int rowId, int col, float* out);
    virtual void GetIntByRowId(int rowId, int col, int* out);
    virtual void GetBoolByRowId(int rowId, int col, bool* out);
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void GetCellTypeByRowId(int rowId, int col, int* out);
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

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class String {
public:
    std::wstring ToLowerAscii();
    void IntToWide(int value);
    void FloatToWide(float value);
};

extern CRules* g_rules;
unsigned int Crc32Wide(void*, int);

__forceinline unsigned HashLower(const std::wstring& s) { int n = s.size; void* p; if (s.capacity >= 8) p = s.ptr; else p = (void*)s.buf; return Crc32Wide(p, n); }

class GuiFSCommand {
public:
    static void Get2DAValueByColumnName(GuiMovie* movie, const char* text);
};

struct FSValue {
    __forceinline FSValue(const wchar_t* p) : type(5), str(p) {}
    int type;
    int unk4;
    const wchar_t* str;
    int unk12;
};

// FUNCTION: 0x00521320
void GuiFSCommand::Get2DAValueByColumnName(GuiMovie* movie, const char* text)
{
    std::wstringstream stream;
    std::ios_base* ios = (std::wvirtual*)&stream;
    int state = ios->state;
    int flags = state ? 0 : 4;
    ios->clear(flags, false);
    std::operator<<(stream, text);
    int inputTable;
    {
    int tableId = 0;
    stream >> tableId;
    inputTable = tableId;
    }
    int inputRow;
    {
    union { int rowId; } value;
    value.rowId = 0;
    stream >> value.rowId;
    inputRow = value.rowId;
    }
    std::wstring key;
    key.FUN_004C4BE0(stream);
    unsigned col = HashLower(((String*)&key)->ToLowerAscii());
    std::wstring result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(inputTable);
    if (table != 0) {
        const int rowId = inputRow;
        int type = -1;
        table->GetCellTypeByRowId(rowId, col, &type);
        if (type == 1) {
            int intVal = 0;
            table->GetIntByRowId(rowId, col, &intVal);
            ((String*)&result)->IntToWide(intVal);
        } else if (type == 2) {
            float f = 0.0f;
            table->GetFloatByRowId(rowId, col, &f);
            ((String*)&result)->FloatToWide(f);
        } else if (type == 3) {
            bool b = false;
            table->GetBoolByRowId(rowId, col, &b);
            ((String*)&result)->IntToWide(b ? 1 : 0);
        } else if (type == 0 || type == 4) {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    const wchar_t* p = result.ptr;
    if (result.capacity < 8) p = result.buf;
    movie->SetFSCommandReturnValue((int)&FSValue(p));
}



