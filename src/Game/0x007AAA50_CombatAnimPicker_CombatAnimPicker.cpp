namespace std {
template<class A, class B> struct pair {
 A first; B second;
 pair() : first(), second() {}
 pair(const A& a, const B& b) : first(a), second(b) {}
};
}
struct TreeNode {
 TreeNode *left, *parent, *right;
 int unkC[3];
 unsigned char unk18, isNil;
};
namespace std {
template<class T> struct _Tree {
 int unk0; TreeNode* head; unsigned size; int unkC;
 TreeNode* _Buynode();
 _Tree() {
  head = _Buynode(); head->isNil = 1;
  head->parent = head; head->left = head; head->right = head; size = 0;
 }
 ~_Tree();
};
}
template<class K, class V> struct Map {
 std::_Tree<V> map;
 V defaultValue;
 Map(const V& v = V()) : map() { defaultValue = v; }
};
class CombatAnimTable {
public:
 CombatAnimTable(); ~CombatAnimTable();
 int unk[0x14];
};
class CombatAnimPicker : public CombatAnimTable {
public:
 CombatAnimPicker();
 Map<unsigned, std::pair<unsigned, unsigned> > lastPickByAttacker;
};
// FUNCTION: 0x007AAA50
CombatAnimPicker::CombatAnimPicker() {}

