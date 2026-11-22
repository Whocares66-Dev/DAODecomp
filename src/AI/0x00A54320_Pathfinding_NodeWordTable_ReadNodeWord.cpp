#include <string.h>

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
 int pad0; T* first; T* last; T* end;
 vector() : first(0), last(0), end(0) {}
 vector(const vector& o) : first(o.first), last(o.last), end(o.end) {}
 unsigned int size() const { if (first == 0) return 0; return last-first; }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 ~vector() {}
 void resize(unsigned int n, T value);
 void resize(unsigned int n) { resize(n, T()); }
};
struct _Tree_node { _Tree_node *left, *parent, *right; unsigned int key; int val; };
template<class K, class V> struct map {
 int pad0; _Tree_node* head; int sz;
 struct iterator { map* owner; _Tree_node* node; };
 __declspec(noalias) iterator find(const K& key);
 __declspec(noalias) V& operator[](const K& key);
};
}
namespace Pathfinding {
class NodeWordTable {
public:
 std::map<unsigned int, int> words;
 std::vector<std::vector<unsigned int> > blocks;
 unsigned int gridWidthWords;
 int unk20;
 int BlockIndex(unsigned int node);
 int CellInBlock(unsigned int node);
 void ReadNodeWord(unsigned int node, unsigned int* out);
};
}
int Pathfinding::NodeWordTable::BlockIndex(unsigned int node) { return (int)(((node >> 4) & 0xfff) * gridWidthWords + (node >> 0x14)); }

// FUNCTION: 0x00A54320
void Pathfinding::NodeWordTable::ReadNodeWord(unsigned int node, unsigned int* out)
{
 unsigned int key = BlockIndex(node);
 std::map<unsigned int,int>::iterator it = words.find(key);
 std::map<unsigned int,int>* const& owner = it.owner;
 std::_Tree_node* head = words.head;
 if (!owner || owner != &words) _invalid_parameter_noinfo();
 std::_Tree_node* entry = it.node;
 if (entry != head) {
  if (!owner) _invalid_parameter_noinfo();
  if (entry == owner->head) _invalid_parameter_noinfo();
  std::vector<unsigned int>& b = blocks[entry->val];
  *out = b[CellInBlock(node)];
  return;
 }
 if (unk20 < blocks.size()) {
  unsigned int orig = node;
  node = BlockIndex(orig);
  words[node] = unk20;
  std::vector<unsigned int>& b = blocks[unk20];
  *out = b[CellInBlock(orig)];
  ++unk20;
  return;
 }
 ++unk20;
 key = BlockIndex(node);
 words[key] = blocks.size();
 blocks.resize(blocks.size() + 1);
 std::vector<unsigned int>& newBlock = blocks[blocks.size() - 1];
 unsigned int zero;
 memset(&zero, 0, sizeof zero);
 newBlock.resize(0x100, zero);
 std::vector<unsigned int>& b = blocks[blocks.size() - 1];
 *out = b[CellInBlock(node)];
}
