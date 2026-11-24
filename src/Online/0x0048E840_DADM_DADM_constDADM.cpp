#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
namespace std {


template<class T>
class vector {
public:
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk[4];
};

template<class T>
class deque {
public:
    deque(const deque& other);
    __forceinline deque(const volatile deque& other) { this->deque::deque(const_cast<const deque&>(other)); }
    ~deque() throw();
    int unk[5];
};
}

struct DADMBlock {
    int v[0x40];
};

class DADM {
public:
    DADM(const DADM& other);
    ~DADM() throw();
    std::wstring unk0;
    int unk1C;
    unsigned char unk20;
    unsigned char unk21;
    char pad22[2];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    unsigned short unk44;
    char pad46[2];
    int unk48;
    DADMBlock unk4C;
    int unk14C;
    unsigned char unk150;
    char pad151[3];
    int unk154;
    unsigned char unk158;
    unsigned char unk159;
    unsigned char unk15A;
    unsigned char unk15B;
    unsigned char unk15C;
    unsigned char unk15D;
    unsigned char unk15E;
    unsigned char unk15F;
    unsigned char unk160;
    unsigned char unk161;
    unsigned char unk162;
    unsigned char unk163;
    unsigned char unk164;
    char pad165[3];
    std::deque<unsigned int> queue;  // +0x168
    int unk17C;
    int unk180;
    int unk184;
    int unk188;
    std::vector<unsigned int> listA;  // +0x18c
    std::vector<unsigned int> listB;  // +0x19c
    std::vector<unsigned int> listC;  // +0x1ac
};

// FUNCTION: 0x0048E840
DADM::DADM(const DADM& other)
    : unk0(other.unk0),
      unk1C(other.unk1C),
      unk20(other.unk20),
      unk21(other.unk21),
      unk24(other.unk24),
      unk28(other.unk28),
      unk2C(other.unk2C),
      unk30(other.unk30),
      unk34(other.unk34),
      unk38(other.unk38),
      unk3C(other.unk3C),
      unk40(other.unk40),
      unk44(other.unk44),
      unk48(other.unk48),
      unk4C(other.unk4C),
      unk14C(other.unk14C),
      unk150(other.unk150),
      unk154(other.unk154),
      unk158(other.unk158),
      unk159(other.unk159),
      unk15A(other.unk15A),
      unk15B(other.unk15B),
      unk15C(other.unk15C),
      unk15D(other.unk15D),
      unk15E(other.unk15E),
      unk15F(other.unk15F),
      unk160(other.unk160),
      unk161(other.unk161),
      unk162(other.unk162),
      unk163(other.unk163),
      unk164(other.unk164),
      queue(static_cast<const volatile std::deque<unsigned int>&>(other.queue)),
      unk17C(other.unk17C),
      unk180(other.unk180),
      unk184(other.unk184),
      unk188(other.unk188),
      listA(other.listA),
      listB(other.listB),
      listC(other.listC)
{
}
