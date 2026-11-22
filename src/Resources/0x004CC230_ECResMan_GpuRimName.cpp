// Candidate for 0x004CC230 ECResMan::GpuRimName.
#include "ECBase/ECString.h"

struct SearchTraits : std::char_traits<wchar_t> {};
typedef std::basic_string<wchar_t, SearchTraits> SearchString;

class ECResMan {
public:
    static void GpuRimName(void* name);
};


#pragma inline_depth(0)
// FUNCTION: 0x004CC230
void ECResMan::GpuRimName(void* name)
{
    SearchString* s = (SearchString*)name;
    int idx = s->find_first_of(L"\\:", 0xffffffff);
    if (idx >= 0) {
        *s = s->substr(idx + 1, 0xffffffff);
    }
    typedef unsigned (SearchString::*HeaderRfind)(wchar_t, unsigned) const;
    typedef unsigned (SearchString::*CallerRfind)(wchar_t) const;
    unsigned dot = (s->*reinterpret_cast<CallerRfind>(static_cast<HeaderRfind>(&SearchString::rfind)))(L'.');
    if ((int)dot >= 0) {
        ((ECBase::ECString*)name)->Insert(L".gpu", dot);
        return;
    }
    ((ECBase::ECString*)name)->Assign(L"");
}





