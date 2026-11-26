// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"

typedef GTL::ghash_set_uncached<void*, GTL::gidentity_hash<void*> > HashSet8;

// Returns a const_iterator pointing to the first occupied 8-byte bucket in the hash table.
// FUNCTION: 0x00961140 std::ghash_set::begin
template HashSet8::const_iterator HashSet8::base_class::begin() const;
