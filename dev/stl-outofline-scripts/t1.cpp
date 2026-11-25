#include <list>
#include <vector>
struct A { std::list<int> l; void Add(int x); };
void A::Add(int x) { l.push_back(x); }
void B(std::list<int>& l, int x) { l.push_back(x); l.push_back(x+1); }
struct V { std::vector<void*> v; ~V(); };
V::~V() {}
