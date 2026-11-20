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

struct GuiMovieEntry { int d[5];   bool operator==(const GuiMovieEntry& o) const { return d[0] == o.d[0]; } bool operator<(const GuiMovieEntry& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x0052B200 std::copy<GuiMovieEntry*>
void* g_0_0 = (void*)(GuiMovieEntry*(*)(GuiMovieEntry*,GuiMovieEntry*,GuiMovieEntry*))&std::copy<GuiMovieEntry*,GuiMovieEntry* >;
void* g_0_1 = (void*)(GuiMovieEntry*(*)(GuiMovieEntry*,GuiMovieEntry*,GuiMovieEntry*))&stdext::unchecked_copy<GuiMovieEntry*,GuiMovieEntry* >;
