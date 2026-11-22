#include "EC/Cutscene/Actor/Action.h"
#include <list>
#include <string>
#include <utility>

namespace std {
template<> wstring::~basic_string();

template<> struct pair<list<wstring>, wstring> {
    list<wstring> first;
    wstring second;
    ~pair();
};
typedef pair<list<wstring>, wstring> SectionContents;

template<> struct pair<wstring, SectionContents> {
    wstring first;
    SectionContents second;
    ~pair();
};
}

// Destroys the section contents, then its name, when a list node is erased.
// FUNCTION: 0x00483980
std::pair<std::wstring, std::SectionContents>::~pair()
{
}
