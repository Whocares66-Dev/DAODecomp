namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

class Offer {
public:
    Offer();
    Offer(const Offer& other);
    ~Offer();
    Offer& operator=(const Offer& other);
    std::wstring unk00;
    std::wstring unk1C;
    std::wstring unk38;
    int unk54;
    std::wstring unk58;
    std::wstring unk74;
    std::wstring unk90;
    std::wstring unkAC;
    std::wstring unkC8;
    std::wstring unkE4;
    std::wstring unk100;
    std::wstring unk11C;
    std::wstring unk138;
    std::wstring unk154;
    unsigned char unk170;
    unsigned char unk171;
    unsigned char unk172;
    unsigned char unk173;
};

// FUNCTION: 0x00497B90
Offer::Offer(const Offer& other)
    : unk00(other.unk00),
      unk1C(other.unk1C),
      unk38(other.unk38),
      unk54(other.unk54),
      unk58(other.unk58),
      unk74(other.unk74),
      unk90(other.unk90),
      unkAC(other.unkAC),
      unkC8(other.unkC8),
      unkE4(other.unkE4),
      unk100(other.unk100),
      unk11C(other.unk11C),
      unk138(other.unk138),
      unk154(other.unk154)
{
    unk170 = other.unk170;
    unk171 = other.unk171;
    unk172 = other.unk172;
    unk173 = other.unk173;
}
