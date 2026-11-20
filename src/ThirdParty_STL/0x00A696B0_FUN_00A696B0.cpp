namespace std {
class wstring { int pad[7]; public: ~wstring(); };
template<class T> class _Tree {
public:
 struct Node { Node *left, *parent, *right; };
 int unk0; Node *head; int count;
 void _Erase(Node*);
 __forceinline void clear() { _Erase(head->parent); head->parent = head; count = 0; head->left = head; head->right = head; }
 struct iterator { _Tree* tree; Node* node; };
 iterator FUN_007A7EC0(iterator, iterator);
 __forceinline ~_Tree() { iterator first = {this, head->left}; iterator last = {this, head}; FUN_007A7EC0(first, last); operator delete(head); head = 0; count = 0; }
};
}
struct Elem12 { int a,b,c; };
class Resources { public: void Release(); __forceinline ~Resources() { Release(); } };
class Object {
 int unk0;
 std::wstring text;
 std::_Tree<Elem12> tree;
 int pad[3];
 Resources resources;
public:
 ~Object();
};
// Clears the tree and releases the object's resources.
// FUNCTION: 0x00A696B0
Object::~Object() {
 tree.clear();
}


