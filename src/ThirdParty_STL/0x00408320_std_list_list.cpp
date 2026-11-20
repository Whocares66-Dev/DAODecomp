#include <list>
#include <string>
#include <utility>

template<> std::basic_string<wchar_t>::~basic_string();
typedef std::pair<unsigned int, std::wstring> Item;
class ListWithDefault {
public:
    std::list<Item> items;
    Item def;
    ~ListWithDefault();
};
// FUNCTION: 0x00408320
ListWithDefault::~ListWithDefault() {}
