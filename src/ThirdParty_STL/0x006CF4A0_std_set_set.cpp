#include <set>
#include <memory>
#include <utility>

// The constructor and assignment operator prove a 12-byte tree followed by
// an owned four-byte default-value pointer. These real VC8 types have that
// ownership layout and emit its compiler-generated destructor.
typedef std::pair<std::set<int>, std::auto_ptr<int> > SetStorage;
// FUNCTION: 0x006CF4A0 std::pair<std::set<int>,std::auto_ptr<int> >::~pair
void DestroySetStorage(SetStorage* storage) { storage->~SetStorage(); }
