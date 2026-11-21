namespace std {
template<class T> class vector { public: int unk0; T* first; T* last; T* end; void push_back(const T&); void resize(unsigned int); };
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray { public:
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
 void* GetAt(unsigned int n) { if (n < size()) return &(*this)[n]; return &s_default; }
 void resize(unsigned int n);
 int unk0; T* first; T* last; T* end; static T s_default;
}; }
void* __cdecl operator_new(unsigned int);
namespace GUI {
class DebugWorldSpaceTextFloaty;
template<class T> class FloatyPool { public: std::vector<void*> blocks; ECBase::ECDynArray<T*> items; bool Grow(unsigned int count); };
// FUNCTION: 0x0063DB60
template<class T> bool FloatyPool<T>::Grow(unsigned int count) {
 if (count <= 1) count = 1;
 T* p = (T*)operator_new(count << 7);
 if (p == 0) return false;
 blocks.push_back((void*)p);
 unsigned int used = items.size();
 items.resize(used + count);
 for (unsigned int i = 0; i < count; i++, p = (T*)((char*)p + 0x80))
  *(T**)items.GetAt(used + i) = p;
 return true;
}
template bool FloatyPool<DebugWorldSpaceTextFloaty>::Grow(unsigned int);
}
