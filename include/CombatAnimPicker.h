#pragma once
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
 ~_Tree() {}
};
}
class CombatAnimTable {
public:
 CombatAnimTable(); ~CombatAnimTable();
 int unk[0x14];
};
class CombatAnimPickerTemp {
public:
 ~CombatAnimPickerTemp() {}
 int a, b;
};
class CombatAnimPickerMap : public std::_Tree<std::pair<unsigned, unsigned> > {
public:
 void FUN_007A7EC0(CombatAnimPickerTemp*, void*, int, void*, void*);

 std::pair<unsigned, unsigned> defaultValue;
 CombatAnimPickerMap(const std::pair<unsigned, unsigned>& v = std::pair<unsigned, unsigned>()) { defaultValue = v; }
};
class CombatAnimPicker : public CombatAnimTable {
public:
 CombatAnimPicker();
 ~CombatAnimPicker();
 CombatAnimPickerMap lastPickByAttacker;

};


