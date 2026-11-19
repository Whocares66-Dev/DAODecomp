namespace std {
class wstring {
public:
    int buf[6];
    ~wstring();
};
}

namespace NameRegistry {
class Entry44 {
public:
    std::wstring unk00;
    int unk18[4];
    std::wstring unk28;
    ~Entry44();
};
}

// FUNCTION: 0x00A32240
NameRegistry::Entry44::~Entry44() {}
