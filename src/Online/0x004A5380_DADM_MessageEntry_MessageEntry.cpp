namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace DADM {
class MessageEntry {
public:
    int unk0;
    std::wstring name4;
    std::wstring name20;
    std::wstring name3c;
    MessageEntry();
    ~MessageEntry();
};
}

// FUNCTION: 0x004A5380
DADM::MessageEntry::~MessageEntry()
{
}
