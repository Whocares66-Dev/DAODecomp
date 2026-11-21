#include <vector>
namespace Online {
struct DatedRecord {
    DatedRecord();
    DatedRecord(const DatedRecord&);
    ~DatedRecord();
    int data[0x25];
};
}
namespace std {
template<> void vector<Online::DatedRecord>::resize(unsigned int, Online::DatedRecord);
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
template<> ECDynArray<Online::DatedRecord>::ECDynArray(unsigned int n);
// FUNCTION: 0x0048F110
ECDynArray<Online::DatedRecord>::ECDynArray(unsigned int n) {
    if (n > 0) resize(n, Online::DatedRecord());
}
}
