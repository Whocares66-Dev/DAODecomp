// Candidate for 0x00520870 GuiFSCommand::GetM2DAValueByIndex. Check: python tools/daocheck.py <this file>

#include "C2DASource.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0;
    wchar_t* ptr;
    wchar_t buffer[8];
    unsigned int capacity;
};

class ios_base { public: void clear(int, bool); int pad[10]; int state; };
template<class T> struct char_traits {};
template<class T, class Traits> class basic_istream : virtual public ios_base {
public:
    void* operator>>(int* value);
    void* operator>>(unsigned int* value);
    int pad[0x13];
};

class wostream {
public:
    char pad[4];
};

void* operator<<(wostream& os, const char* text);

template<class T> class allocator;
template<class T, class Traits, class Allocator> class basic_stringstream {
public:
    basic_stringstream();
    ~basic_stringstream();
    int unk0;
    basic_istream<wchar_t, char_traits<wchar_t> > is;
    int tail[2];
};
typedef basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstringstream;
}



class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void GetM2DAValueByIndex(GuiMovie* movie, const char* text);
};

struct RulesData {
    char pad[4];
    GdaStore* gdaStore;
};
struct GameRules {
    RulesData CRules_data;
};
extern GameRules* g_rules;

struct ReturnValue {
    int type;
    int pad;
    union { double value; int ptr; unsigned char boolean; };
};

// FUNCTION: 0x00520870
void GuiFSCommand::GetM2DAValueByIndex(GuiMovie* movie, const char* text)
{
    std::wstringstream ss;
    ReturnValue ret;
    unsigned int col;
    int parsedTable;
    int rowIndex;
    {
        int tableId;
        int row;

        std::ios_base* ios = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss;
        int state = ios->state;
        int flags = state ? 0 : 4;
        ios->clear(flags, false);
        std::operator<<(*(std::wostream*)((char*)&ss + 8), text);
        tableId = 0;
        ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss)->operator>>(&tableId);
        row = 0;
        ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss)->operator>>(&row);
        col = 0;
        ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss)->operator>>(&col);
        parsedTable = tableId;
        rowIndex = row;
    }
    std::wstring s;
    ret.type = 1;
    ret.ptr = 0;
    GdaStore* store = g_rules->CRules_data.gdaStore;
    C2DASource* src = store->FindTable(parsedTable);
    if (src != 0) {
        int cellType = -1;
        src->GetCellTypeByIndices(rowIndex, col, &cellType);
        if (cellType == 1) {
            int value = 0;
            src->GetIntByIndices(rowIndex, col, &value);
            ret.value = (double)value;
            ret.type = 3;
        } else if (cellType == 2) {
            float value = 0.0f;
            src->GetFloatByIndices(rowIndex, col, &value);
            ret.value = (double)value;
            ret.type = 3;
        } else if (cellType == 3) {
            unsigned char b = 0;
            src->GetBoolByIndices(rowIndex, col, &b);
            ret.type = 2;
            ret.boolean = b;
        } else if (cellType == 0 || cellType == 4) {
            src->GetStringByIndices(rowIndex, col, &s);
            wchar_t* result = s.ptr;
            if (s.capacity < 8) result = (wchar_t*)&s.ptr;
            ret.type = 5;
            ret.ptr = (int)result;
        }
    }
    movie->SetFSCommandReturnValue((int)&ret);
}
