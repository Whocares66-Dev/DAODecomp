namespace ECMemory {
    void operator_delete(void* p);
}

struct NamedEntry;

namespace std {
template <class T> struct list {
    int pad0;
    void* head;
    int pad[2];
    void clear();
};
struct wstring {
    int pad[7];
    ~wstring();
};
}

class Resources {
public:
    ~Resources();
    void Release();
    int pad[7];
};

class CCCreatureMember9A4Base {
public:
    ~CCCreatureMember9A4Base() {
        if (unk14 != 0)
            ECMemory::operator_delete((void*)unk14);
        unk14 = 0;
        unk18 = 0;
        unk1C = 0;
        std::list<NamedEntry>* p = &lst04;
        p->clear();
        ECMemory::operator_delete(p->head);
        p->head = 0;
    }
    int unk00;
    std::list<NamedEntry> lst04;
    int unk14;
    int unk18;
    int unk1C;
    int pad20[2];
};

class CCCreatureMember9A4 : public CCCreatureMember9A4Base {
public:
    ~CCCreatureMember9A4();
    std::wstring name28;
    Resources res44;
};

// FUNCTION: 0x006B0F10
CCCreatureMember9A4::~CCCreatureMember9A4()
{
}
