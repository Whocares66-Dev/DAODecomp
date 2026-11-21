namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
private:
    int pad[7];
};

template<class K, class V>
class map {
public:
    struct node { node* first; };
    struct iterator { map* owner; node* ptr; iterator(map* m, node* p):owner(m),ptr(p){} };
    iterator erase(iterator a, iterator b);
    void _Copy(const map& other);
    map& operator=(const map& other) {
        this->erase(iterator(this, head->first), iterator(this, head));
        this->_Copy(other);
        return *this;
    }
    int pad0;
    node* head;
    int pad8;
};
}

namespace Fesl {
class FeslDateTime {
public:
    FeslDateTime();
    ~FeslDateTime();
    FeslDateTime& operator=(const FeslDateTime& other);
private:
    int unk0[3];
};
}

namespace ECFileAccess {
class ImageTextInfo {
public:
    ImageTextInfo(std::wstring text);
    ImageTextInfo& operator=(const ImageTextInfo& other) {
        if (this != &other) {
            this->map0 = other.map0;
            this->third = other.third;
            this->fourth = other.fourth;
        }
        return *this;
    }
private:
    std::map<std::wstring, std::wstring> map0;
    std::wstring third;
    std::wstring fourth;
};
}

namespace Online {
class DatedRecord : public Fesl::FeslDateTime {
public:
    DatedRecord();
    DatedRecord& operator=(const DatedRecord& other);
private:
    std::wstring first;
    std::wstring second;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char pad46[2];
    int unk48;
    int unk4c;
    ECFileAccess::ImageTextInfo imageTextInfo;
};
}

// FUNCTION: 0x00485DE0
namespace Online {
DatedRecord& DatedRecord::operator=(const DatedRecord& other) {
    Fesl::FeslDateTime::operator=(other);
    this->first = other.first;
    this->second = other.second;
    this->unk44 = other.unk44;
    this->unk45 = other.unk45;
    this->unk48 = other.unk48;
    this->unk4c = other.unk4c;
    this->imageTextInfo = other.imageTextInfo;
    return *this;
}
}
