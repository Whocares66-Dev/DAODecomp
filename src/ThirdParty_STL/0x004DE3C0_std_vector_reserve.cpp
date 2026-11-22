#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

// Keep range destruction out of line, as in the original instantiation.
template<> void std::vector<Gff4::Template>::_Destroy(Gff4::Template*, Gff4::Template*) throw();

// FUNCTION: 0x004DE3C0 std::vector<Gff4::Template>::reserve
template void std::vector<Gff4::Template>::reserve(std::vector<Gff4::Template>::size_type);
