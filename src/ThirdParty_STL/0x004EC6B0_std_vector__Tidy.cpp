#include <vector>
namespace Gff4 {
struct StructReader { int a,b,c,d; StructReader():a(0),b(0),d(0) {} };
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 void _Tidy(bool eraseAll);
};
template<class T> void ECDynArray<T>::_Tidy(bool eraseAll) {
 if (eraseAll) { clear(); std::vector<T>().swap(*this); }
 else if (!empty()) resize(0,T());
}
}
// FUNCTION: 0x004EC6B0 ECBase::ECDynArray<Gff4::StructReader>::_Tidy
template void ECBase::ECDynArray<Gff4::StructReader>::_Tidy(bool);
