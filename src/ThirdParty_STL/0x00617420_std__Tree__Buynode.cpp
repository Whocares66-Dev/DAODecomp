void* __cdecl operator_new(unsigned int size);
struct LodMapTraits { unsigned int a,b,c,d,e; };
namespace std {
template<class T> class _Tree {
public:
 struct Node { Node* left; Node* parent; Node* right; T value; unsigned char color; bool isNil; };
 static Node* __stdcall _Buynode(Node* left, Node* parent, Node* right, T* value, unsigned char color) {
  Node* p = (Node*)operator_new(0x24);
  if (p) { p->left=left; p->parent=parent; p->right=right; p->value=*value; p->color=color; p->isNil=false; }
  return p;
 }
};
}
// FUNCTION: 0x00617420 std::_Tree<LodMapTraits>::_Buynode
template std::_Tree<LodMapTraits>::Node* __stdcall std::_Tree<LodMapTraits>::_Buynode(Node*, Node*, Node*, LodMapTraits*, unsigned char);
