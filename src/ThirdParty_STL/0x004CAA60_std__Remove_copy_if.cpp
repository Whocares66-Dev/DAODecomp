#include <vector>
#include <algorithm>
namespace Multithreading { class SynchSafePointerListBase; }
typedef Multithreading::SynchSafePointerListBase* P;
typedef std::vector<P>::iterator Iter;
typedef bool (*Pred)(P);
// FUNCTION: 0x004CAA60 std::_Remove_copy_if
template Iter std::_Remove_copy_if(P*, P*, Iter, Pred, std::_Range_checked_iterator_tag);
