namespace std {
template<class T> class _Tree {
public:
 struct Node { Node *left, *parent, *right; unsigned short key; char pad[0x1f]; unsigned char nil; };
 struct const_iterator { _Tree* tree; Node* node; void _Dec(); };
};
template<class K, class V> class map {
public:
 typedef _Tree<int>::Node Node;
 typedef _Tree<int>::const_iterator iterator;
 struct result { iterator iter; bool inserted; };
 char pad[4]; Node* volatile head;
 iterator* _Insert(iterator*, bool, Node*, const K*);
 result* FUN_00842A10(result*, const K*);
};
}
// Inserts a value in the tree when its key is absent.
// FUNCTION: 0x00842A10
std::map<unsigned short, int>::result* std::map<unsigned short, int>::FUN_00842A10(result* __restrict out, const unsigned short* key) {
 Node* parent = head;
 Node* cur = parent->parent;
 bool left = true;
 while (!cur->nil) {
  parent = cur;
  left = *key < cur->key;
  cur = left ? cur->left : cur->right;
 }
 iterator it; it.node = parent; it.tree = (std::_Tree<int>*)this;
 if (left) {
  if (parent == head->left) { out->iter = *_Insert(&it, true, parent, key); out->inserted = true; return out; }
  it._Dec();
 }
 if (it.node->key < *key) { out->iter = *_Insert(&it, left, parent, key); out->inserted = true; return out; }
 out->iter = it; out->inserted = false; return out;
}




