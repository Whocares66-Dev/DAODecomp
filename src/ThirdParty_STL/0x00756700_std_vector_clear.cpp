#include <vector>
struct Elem12 { int d[3]; Elem12() {} bool operator==(const Elem12& o) const { return d[0]==o.d[0]; } bool operator<(const Elem12& o) const { return d[0]<o.d[0]; } };
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void Clear(bool release); }; }
// FUNCTION: 0x00756700
void ECBase::ECDynArray<Elem12>::Clear(bool release) {
 if (release) { this->clear(); std::vector<Elem12>().swap(*this); }
 else if (!this->empty()) { this->resize(0); }
}

