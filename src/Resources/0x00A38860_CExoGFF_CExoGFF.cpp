// Candidate for 0x00A38860 CExoGFF::~CExoGFF.

namespace std {
struct wstring {
    ~wstring();
};
}

class CResGFF {
public:
    virtual ~CResGFF();
};

class CExoGFF : public CResGFF {
public:
    int pad0[(0xb4 - 4) / 4];
    std::wstring name;
    virtual ~CExoGFF();
};

// FUNCTION: 0x00A38860
CExoGFF::~CExoGFF() {
}
