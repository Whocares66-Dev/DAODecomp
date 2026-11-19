namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace ECMemory {
    void operator_delete(void* p);
}

namespace NameRegistry {
class Bucket {
public:
    int unk0;
    std::wstring* text4;
    int pad8[14];
    std::wstring name40;
    ~Bucket();
};
}

// FUNCTION: 0x00A32360
NameRegistry::Bucket::~Bucket()
{
    NameRegistry::Bucket* self = this;
    std::wstring* p = self->text4;
    if (p != 0) {
        p->~wstring();
        ECMemory::operator_delete(p);
        self->text4 = 0;
    }
}
