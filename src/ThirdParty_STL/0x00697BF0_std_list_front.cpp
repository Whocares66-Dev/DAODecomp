namespace std {
struct _Tree_iterator_stub { int a, b; };
template<class I, class B> struct pair { I first; B second; pair(); };
template<class T> struct list { void* front(); };
}
struct Stub { void* ListFrontOrDefault(void* it); };
template<class T> void* std::list<T>::front() {
    std::pair<std::_Tree_iterator_stub, bool> local;
    return ((Stub*)this)->ListFrontOrDefault(&local);
}
// FUNCTION: 0x00697BF0 std::list<unsigned int>::front
template void* std::list<unsigned>::front();
