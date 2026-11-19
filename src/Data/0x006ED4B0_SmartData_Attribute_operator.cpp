namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

class TlkString {};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

struct Rec {
    unsigned char a;
    int b;
    std::wstring c;
    unsigned char d;
    unsigned char e;
    unsigned char f;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    Rec rec;
    void* operator=(void* source);
};
}

// FUNCTION: 0x006ED4B0
template <>
void* SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::operator=(void* source)
{
    Rec* r = source ? &((Attribute*)source)->rec : 0;
    this->rec.a = r->a;
    this->rec.b = r->b;
    this->rec.c.operator=(r->c);
    this->rec.d = r->d;
    this->rec.e = r->e;
    this->rec.f = r->f;
    int* q = source ? (int*)((char*)source + 4) : 0;
    this->unk08 = q[1];
    return this;
}
