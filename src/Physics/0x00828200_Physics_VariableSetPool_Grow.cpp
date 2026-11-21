namespace std { template<class T> class vector { public: int unk0; T* first; T* last; T* end; void resize(unsigned int); void push_back(const T&); }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> class ECDynArray { public:
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
 T* At(unsigned int n) { if (n < size()) return &(*this)[n]; return &s_default; }
 void resize(unsigned int); int unk0; T* first; T* last; T* end; static T s_default;
}; }
void* __cdecl operator_new(unsigned int);
namespace Physics {
template<class T> class PhysicsNxClothVariableSet;
template<class T> class VariableSetPool { public: bool Grow(unsigned int); std::vector<void*> blocks; ECBase::ECDynArray<T*> records; };
// FUNCTION: 0x00828200
template<> bool VariableSetPool<PhysicsNxClothVariableSet<float> >::Grow(unsigned int count) {
 if (count <= 1) count = 1;
 PhysicsNxClothVariableSet<float>* p = (PhysicsNxClothVariableSet<float>*)operator_new(count << 4);
 if (!p) return false;
 blocks.push_back((void*)p);
 unsigned int used = records.size();
 records.resize(used + count);
 for (unsigned int i = 0; i < count; i++, p = (PhysicsNxClothVariableSet<float>*)((char*)p + 0x10))
  *records.At(used + i) = p;
 return true;
}
}
