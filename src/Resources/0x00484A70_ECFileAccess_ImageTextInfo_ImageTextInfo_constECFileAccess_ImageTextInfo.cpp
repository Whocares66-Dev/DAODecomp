// Candidate for 0x00484A70 ECFileAccess::ImageTextInfo::ImageTextInfo(const ECFileAccess::ImageTextInfo&). Check: python tools/daocheck.py <this file>

namespace std {
template<class K, class V>
struct map {
    int unk0[3];
    map(const map& other);
    ~map();
};
struct wstring {
    int unk0[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECFileAccess {
class ImageTextInfo {
public:
    ImageTextInfo(const ImageTextInfo& other);
    std::map<std::wstring, std::wstring> entries;
    std::wstring defaultKey;
    std::wstring defaultValue;
};
}

// FUNCTION: 0x00484A70
ECFileAccess::ImageTextInfo::ImageTextInfo(const ImageTextInfo& other)
    : entries(other.entries), defaultKey(other.defaultKey), defaultValue(other.defaultValue)
{
}
