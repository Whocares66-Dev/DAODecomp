// best attempt, score 58 (0 = match), GPT-6.1 Terra (Codex): Best score 58, differences at +0xf4 to +0x10d, +0x11d to +0x12e, +0x14c to +0x15e: same size and calls, remaining instruction scheduling around output initialization and virtual calls. Matched stream layout, reused row and table locals, and split store access; reference, pointer, union, signedness and inline helper variations did not change scheduling. Suspect optimizer alias and local lifetime shape.
// Candidate for 0x00520F80 GuiFSCommand::Get2DAValueByRowIndexColumnHash.

#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h still embeds an older, partial C2DASource declaration.
// Isolate that declaration while using the complete verified interface above.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource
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
    char proxy[4];
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned size;
    unsigned capacity;
};
}



class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class String {
public:
    void IntToWide(int value);
    void FloatToWide(float value);
};

extern CRules* g_rules;

class GuiFSCommand {
public:
    static void Get2DAValue(GuiMovie* movie, const char* text);
};

struct FSValue {
    int type;
    int unk4;
    const wchar_t* str;
    int unk12;
};

// FUNCTION: 0x00520D30
void GuiFSCommand::Get2DAValue(GuiMovie* movie, const char* text)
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
    int col = 0;
    stream >> (unsigned int&)col;
    std::wstring result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(inputTable));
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
            unsigned char b = 0;
            table->GetBoolByRowId(rowId, col, &b);
            ((String*)&result)->IntToWide(b ? 1 : 0);
        } else if (type == 0 || type == 4) {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    FSValue ret;
    const wchar_t* p = result.ptr;
    if (result.capacity < 8) p = result.buf;
    ret.type = 5;
    ret.str = p;
    movie->SetFSCommandReturnValue((int)&ret);
}



