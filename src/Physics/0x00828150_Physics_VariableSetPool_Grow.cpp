namespace std { template<class T> class vector { public: int unk0; T* first; T* last; T* end; void resize(unsigned int); void push_back(const T&); }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> class ECDynArray { public:
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
 void* GetAt(unsigned int index) { if (index < size()) return &(*this)[index]; return &s_default; }
 void resize(unsigned int); int pad0; T* first; T* last; T* end; static T s_default;
}; }
void* __cdecl operator_new(unsigned int);
namespace Physics {
class PhysicsNxActorVariableSet_Unknown16;
template<class T> class VariableSetPool { public: unsigned char Grow(unsigned int); std::vector<void*> blocks; ECBase::ECDynArray<T*> records; unsigned int usedCount; };
// FUNCTION: 0x00828150
template<> unsigned char VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::Grow(unsigned int count) {
 if (count <= 1) count = 1;
 PhysicsNxActorVariableSet_Unknown16* p = (PhysicsNxActorVariableSet_Unknown16*)operator_new(count << 4);
 if (p == 0) return 0;
 blocks.push_back((void*)p);
 unsigned int used = records.size();
 records.resize(used + count);
 for (unsigned int i = 0; i < count; i++, p = (PhysicsNxActorVariableSet_Unknown16*)((char*)p + 0x10))
  *(PhysicsNxActorVariableSet_Unknown16**)records.GetAt(used + i) = p;
 return 1;
}
}
