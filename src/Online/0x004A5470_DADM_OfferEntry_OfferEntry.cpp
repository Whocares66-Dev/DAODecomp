// Candidate for 0x004A5470 DADM::OfferEntry::OfferEntry.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace DADM {
class OfferEntry {
public:
    OfferEntry();
    std::wstring first;
    std::wstring second;
    std::wstring third;
    std::wstring fourth;
};
}

// FUNCTION: 0x004A5470
DADM::OfferEntry::OfferEntry()
{
}
