#include "C2DASource.h"
namespace std {
class ios_base { public: void clear(int, bool); ~ios_base(); int pad[0xa]; int state; int tail; };
class wvirtual : virtual public ios_base {};
class wprefix { public: int vb; };
template<class T> class char_traits;
template<class T, class Traits> class basic_istream { public: int vb; basic_istream& operator>>(int&); };
class wostream { public: int vb; };
typedef basic_istream<wchar_t, char_traits<wchar_t> > wistream;
class wstringstream : public wistream, public wprefix, public wostream { public: int sb[0x13]; ios_base ios; wstringstream(); ~wstringstream(); };
wostream& operator<<(wostream&, const char*);
class wstring { public: wstring(); ~wstring(); void* FUN_004C4BE0(void*); char proxy[4]; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned size; unsigned capacity; };
}
class String { public: std::wstring ToLowerAscii(); };
class GdaStore { public: C2DASource* FindTable(unsigned int); };
struct Rules { int pad0; GdaStore* gdaStore; };
extern Rules* g_rules;
class GuiTable; class ScriptBackend;
void Gui_Get2DACellAsString(GuiTable*, ScriptBackend*, int, int);
unsigned int Crc32Wide(void*, int);
__forceinline unsigned int Hash(const std::wstring& p) { unsigned n = p.size; void* data; if (p.capacity >= 8) data = p.ptr; else data = (void*)p.buf; return Crc32Wide(data, n); }
class GuiMovie { public: void SetFSCommandReturnValue(int); };
struct FSValue { int type; int unk4; const wchar_t* data; int unk12; __forceinline FSValue(const wchar_t* p) : type(5), data(p) {} };
class GuiFSCommand { public: static void Get2DAValueByRowIndexColumnName(GuiMovie*, const char*); };
// FUNCTION: 0x00521120
void GuiFSCommand::Get2DAValueByRowIndexColumnName(GuiMovie* movie, const char* name)
{
    std::wstringstream ss;
    std::ios_base* ios = (std::wvirtual*)&ss;
    int state = ios->state;
    int flags = state ? 0 : 4;
    ios->clear(flags, false);
    std::operator<<(ss, name);
    int tableId = 0;
    ss >> tableId;
    int row = 0;
    ss >> row;
    std::wstring column;
    column.FUN_004C4BE0(&ss);
    std::wstring result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        unsigned int crc = Hash(((String*)&column)->ToLowerAscii());
        int col = src->FindColumn(crc);
        if (col != -1)
            Gui_Get2DACellAsString((GuiTable*)src, (ScriptBackend*)&result, row, col);
    }
    const wchar_t* p = result.ptr;
    if (result.capacity < 8) p = result.buf;
    movie->SetFSCommandReturnValue((int)&FSValue(p));
}




