#include <vector>
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

}
template<> void std::vector<Gff4::Template>::reserve(unsigned int);
namespace ECBase {
// This wrapper shape is proven by ECDynArray::ReserveIfAboveSize at 0x0072C7E0.
// VC8 std::vector has no _Reserve member; its reserve implementation is the callee.
template<class T> class ECDynArray : public std::vector<T> {
public:
    void ReserveIfAboveSize(unsigned int n);
};
}
// FUNCTION: 0x004DE870
void ECBase::ECDynArray<Gff4::Template>::ReserveIfAboveSize(unsigned int n)
{
    if (n > size())
        reserve(n);
}
