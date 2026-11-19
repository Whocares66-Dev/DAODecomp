namespace std {
class wstring {
public:
    int unk0;
    union {
        unsigned short buf[8];
        unsigned short* ptr;
    } u;
    unsigned size;
    unsigned cap;
};
}

namespace NameRegistry {
class NameRegistry {
public:
    unsigned HashName(std::wstring* name);
private:
    int pad0[0x3fc];
    unsigned* table;
};
}

// FUNCTION: 0x00A32580
unsigned NameRegistry::NameRegistry::HashName(std::wstring* name) {
    unsigned* t = this->table;
    if (t == 0) {
        return 0;
    }
    unsigned h = 0;
    unsigned n = name->size;
    const unsigned short* s = (name->cap >= 8) ? name->u.ptr : name->u.buf;
    for (unsigned i = 0; i < n; ++i) {
        h = (t[s[i]] ^ h) + 0x200 + i;
    }
    return h;
}
