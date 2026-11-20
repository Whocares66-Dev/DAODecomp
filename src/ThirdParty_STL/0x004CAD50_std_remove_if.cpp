#include <vector>
#include <algorithm>
namespace Multithreading { class SynchSafePointerListBase; }
typedef Multithreading::SynchSafePointerListBase* P;
typedef bool (*Predicate)(P);
typedef std::vector<P>::iterator Iter;
// FUNCTION: 0x004CAD50 std::remove_if
template Iter std::remove_if(Iter, Iter, Predicate);
