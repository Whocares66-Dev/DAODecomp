#include <string>
#include <list>
#include <vector>
#include <map>
#include <set>
#include <deque>
#include <algorithm>
struct S { int a; float b; bool operator==(const S&o) const {return a==o.a;} bool operator<(const S&o) const {return a<o.a;} bool operator>(const S&o) const {return a>o.a;} };
template class std::basic_string<wchar_t>;
template class std::basic_string<char>;
template class std::list<int>;
template class std::list<S>;
template class std::vector<int>;
template class std::vector<void*>;
template class std::vector<S>;
template class std::vector<float>;
template class std::map<int,int>;
template class std::map<int,S>;
template class std::set<int>;
template class std::deque<int>;
