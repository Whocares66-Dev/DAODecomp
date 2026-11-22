#include "CRules.h"  // verified class header (tools/adopt.py)

// CRules.h declares a shorter version of the same virtual interface.
namespace FullTableInterface {
#include <C2DASource.h>
}

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int hdr;
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    unsigned size;
    unsigned capacity;
};

class ios_base { public: void clear(int, bool); int pad[10]; int state; };
class wostream {
public:
    int pad;
};

template<class T> struct char_traits {};
template<class T, class Traits> class basic_istream : virtual public ios_base {
public:
    int pad;
    basic_istream& operator>>(int& value);
    basic_istream& operator>>(unsigned int& value);
};

template<class T> class allocator;
template<class T, class Traits, class Alloc> class basic_stringstream {
public:
    basic_stringstream();
    ~basic_stringstream();

    int vb;
    int in;
    wostream out;
    int rest[0x1f];
};

typedef basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstringstream;
wostream& operator<<(wostream& stream, const char* text);
}

extern CRules* g_rules;

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void GetM2DAValue(GuiMovie* movie, const char* text);
};

struct ReturnValue {
    int type;
    int pad;
    union { double value; const wchar_t* text; unsigned char boolean; };
};

// FUNCTION: 0x00520AD0
void GuiFSCommand::GetM2DAValue(GuiMovie* movie, const char* text)
{
    std::wstringstream ss;
    ReturnValue ret;
    unsigned int col;
    int parsedTable;
    int rowId;
    {
        int tableId;
        int row;

        std::ios_base* ios = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss;
        int state = ios->state;
        int flags = state ? 0 : 4;
        ios->clear(flags, false);
        std::operator<<(ss.out, text);
        tableId = 0;
        (*(std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss) >> tableId;
        row = 0;
        (*(std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss) >> row;
        col = 0;
        (*(std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss) >> col;
        parsedTable = tableId;
        rowId = row;
    }
    std::wstring s;
    ret.type = 1;
    ret.text = 0;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(parsedTable);
    if (src != 0) {
        int cellType = -1;
        reinterpret_cast<FullTableInterface::C2DASource*>(src)->GetCellTypeByRowId(rowId, col, &cellType);
        if (cellType == 1) {
            int value = 0;
            src->GetIntByRowId(rowId, col, &value);
            ret.value = (double)value;
            ret.type = 3;
        } else if (cellType == 2) {
            float value = 0.0f;
            src->GetFloatByRowId(rowId, col, &value);
            ret.value = (double)value;
            ret.type = 3;
        } else if (cellType == 3) {
            unsigned char b = 0;
            src->GetBoolByRowId(rowId, col, &b);
            ret.type = 2;
            ret.boolean = b;
        } else if (cellType == 0 || cellType == 4) {
            src->GetStringByRowId(rowId, col, &s);
            const wchar_t* result = s.bx.ptr;
            if (s.capacity < 8) result = s.bx.buf;
            ret.type = 5;
            ret.text = result;
        }
    }
    movie->SetFSCommandReturnValue((int)&ret);
}
