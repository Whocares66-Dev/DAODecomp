namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
};
}

class NamedWStringMap {
public:
    NamedWStringMap(int x);
    ~NamedWStringMap();
};

namespace Online {
class TextTable {
public:
    int pad0[11];
    TextTable(std::wstring s);
    ~TextTable();
};
}

namespace Input {
class InputNameTable : public Online::TextTable {
public:
    InputNameTable();
    NamedWStringMap map;
};
}

// FUNCTION: 0x00521760
Input::InputNameTable::InputNameTable()
    : Online::TextTable(std::wstring()), map(0)
{
}
