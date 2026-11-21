#include <vector>
namespace Online {
struct HttpRecord {
    HttpRecord();
    HttpRecord(const HttpRecord&);
    ~HttpRecord();
    int data[16];
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
}
// FUNCTION: 0x00490A40
template<> ECBase::ECDynArray<Online::HttpRecord>::ECDynArray(unsigned int n) {
    if (n > 0)
        resize(n, Online::HttpRecord());
}

