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

template<> void std::vector<Gff4::Template>::_Destroy(Gff4::Template*, Gff4::Template*);

// FUNCTION: 0x004DDC80 std::vector<Gff4::Template>::operator=
template std::vector<Gff4::Template>& std::vector<Gff4::Template>::operator=(const std::vector<Gff4::Template>&);
