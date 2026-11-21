#include <set>
template<class T> class DefaultSet {
public:
 typedef typename std::set<T>::iterator Iterator;
 struct Cursor { Iterator first; bool second; };
 std::set<T> tree;
 T* defaultValue;
 const T& Begin(Cursor* out);
};
// FUNCTION: 0x006AD480
 template<class T> const T& DefaultSet<T>::Begin(Cursor* out) {
 if (tree.empty()) { out->second=false; return *defaultValue; }
 out->first=tree.begin(); out->second=true; return *out->first;
}
template class DefaultSet<int>;

