// Candidate for 0x0069F7E0 StringPairEntry::operator=.

namespace std {
struct wstring {
    int pad[7];  // 0x1C bytes
    wstring& operator=(const wstring& other);
};
}

struct StringPairEntry {
    int kind;
    std::wstring first;
    std::wstring second;
    StringPairEntry& operator=(const StringPairEntry& source);
};

// FUNCTION: 0x0069F7E0
StringPairEntry& StringPairEntry::operator=(const StringPairEntry& source) {
    this->kind = source.kind;
    this->first = source.first;
    this->second = source.second;
    return *this;
}
