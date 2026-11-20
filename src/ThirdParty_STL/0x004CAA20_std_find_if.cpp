#include <algorithm>
namespace Multithreading { class SynchSafePointerListBase; }
typedef Multithreading::SynchSafePointerListBase* P;
typedef bool (*Predicate)(P);
// FUNCTION: 0x004CAA20 std::_Find_if
 template P* std::find_if(P*, P*, Predicate);
