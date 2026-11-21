#include <vector>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

// A four-byte POD element gives the original zero-initialization sequence.
// The NxShape* instantiation instead emits a 15-byte forwarding wrapper.
// This element layout represents a possible folded template instantiation;
// the wrapper alone does not establish its original class name.
struct ShapeEntry { NxShape* shape; };

// FUNCTION: 0x0081EEA0 std::vector<ShapeEntry>::resize
template class std::vector<ShapeEntry>;
