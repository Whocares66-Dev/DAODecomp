// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; NAME: 0x0067A970 std::_Tree<Elem>::const_iterator::operator++ cannot be right because real VC8 map headers emit const_iterator::_Inc at this address, confirmed by matched src/ThirdParty_STL/0x0067A970_std__Tree_const_iterator_operator.cpp. Outer key with nontrivial destructor prevents _Erase inlining and matches all bytes.
#include <map>
struct Key { int x; ~Key(); bool operator<(const Key&) const; };
typedef std::map<int,int> Inner;
typedef std::map<Key,Inner*> Outer;
// FUNCTION: 0x00686FE0
void __fastcall clear_maps(Outer* self) {
    for (Outer::iterator i = self->begin(); i != self->end(); ++i)
        delete i->second;
    self->clear();
}
