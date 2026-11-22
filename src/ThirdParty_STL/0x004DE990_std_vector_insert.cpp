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

// FUNCTION: 0x004DE990 std::vector<Gff4::Template>::insert
template std::vector<Gff4::Template>::iterator std::vector<Gff4::Template>::insert(iterator, const Gff4::Template&);
template void std::vector<Gff4::Template>::insert(iterator, size_type, const Gff4::Template&);
