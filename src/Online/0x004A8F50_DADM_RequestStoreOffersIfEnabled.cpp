namespace std {
class wstring {
public:
    ~wstring() throw();
    int unk[5];
};
}

class DADM : public std::wstring {
public:
    void RequestStoreOffersIfEnabled();
    void AddRequestsForStoreOffers();
    int pad0[(0x158 - 0x14) / 4];
    char pad1, pad2, pad3;
    bool unk15b;
    bool unk15c;
};

// FUNCTION: 0x004A8F50
void DADM::RequestStoreOffersIfEnabled()
{
    if (unk15b || unk15c) {
        AddRequestsForStoreOffers();
    }
}
