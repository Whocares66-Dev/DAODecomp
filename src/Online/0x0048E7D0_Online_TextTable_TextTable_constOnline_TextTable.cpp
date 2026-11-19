// Candidate for 0x0048E7D0 Online::TextTable::TextTable_copy.

namespace std {
template <class K, class V>
struct map {
    int unk0;
    int unk4;
    int unk8;
    map(const map& other);
    ~map();
    void* map_copy(void* other);
};

struct wstring {
    int unk0;
    int unk4;
    int unk8;
    int unk12;
    wstring(const wstring& other);
    ~wstring();
    void* wstring_copy(void* source);
};
}

namespace Online {
class TextTable {
public:
    std::map<unsigned int, std::wstring> entries;
    unsigned int unk0C;
    std::wstring text;
    TextTable(const TextTable& other);
    void* TextTable_copy(void* other);
};
}

// FUNCTION: 0x0048E7D0
Online::TextTable::TextTable(const TextTable& other) : entries(other.entries), unk0C(other.unk0C), text(other.text)
{
}
