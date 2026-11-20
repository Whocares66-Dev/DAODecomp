#define _SECURE_SCL 1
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

#pragma inline_depth(255)
#pragma inline_recursion(on)
namespace GUI { namespace HeadPreset {
struct ModelWeight { int d[3]; bool operator==(const ModelWeight& o) const { return d[0] == o.d[0]; } bool operator<(const ModelWeight& o) const { return d[0] < o.d[0]; }
 ModelWeight& operator=(const ModelWeight& o) { d[0]=o.d[0]; d[1]=o.d[1]; d[2]=o.d[2]; if (d[0] == 5) d[1] += 3; return *this; } };
} }
// FUNCTION: 0x007BC960 std::copy<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>
void* g_0_0 = (void*)(GUI::HeadPreset::ModelWeight*(*)(GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*))&std::copy<GUI::HeadPreset::ModelWeight*>;
void* g_0_1 = (void*)(GUI::HeadPreset::ModelWeight*(*)(GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*))&stdext::unchecked_copy<GUI::HeadPreset::ModelWeight*,GUI::HeadPreset::ModelWeight*>;




