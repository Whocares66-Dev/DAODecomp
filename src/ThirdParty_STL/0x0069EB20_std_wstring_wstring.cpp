namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

struct Holder {
    int pad[4];
    std::wstring s;
    ~Holder();
};

// FUNCTION: 0x0069EB20
Holder::~Holder() {}
