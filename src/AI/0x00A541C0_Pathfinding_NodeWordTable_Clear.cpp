#include <string.h>
void _invalid_parameter_noinfo();
namespace std {
struct TreeNode { void* left; void* parent; void* right; };
class _Tree { public: int pad0; TreeNode* head; unsigned int size; void _Erase(void*); };
template<class T> class vector {
public:
 int pad0; T* first; T* last; T* end;
 ~vector() {}
 vector() : first(0), last(0), end(0) {}
 vector(const vector& v) : first(v.first), last(v.last), end(v.end) {}
 unsigned int size() const { if (!first) return 0; return last-first; }
 T& operator[](unsigned int i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
 void resize(unsigned int n, T value);
};
}
namespace Pathfinding { class NodeWordTable { public: std::_Tree words; std::vector<std::vector<unsigned int> > blocks; unsigned int gridWidthWords; int unk20; void Clear(); }; }
// FUNCTION: 0x00A541C0
void Pathfinding::NodeWordTable::Clear() {
 words._Erase(words.head->parent);
 words.head->parent = words.head;
 words.size = 0;
 words.head->left = words.head;
 words.head->right = words.head;
 blocks.resize(blocks.size() < 10 ? blocks.size() : 10, std::vector<unsigned int>());
 unsigned int n = blocks.size();
 while (n > 0) {
  unsigned int len = blocks[n-1].size();
  memset(&blocks[n-1][0], 0, len * 4);
  --n;
 }
 unk20 = 0;
}

