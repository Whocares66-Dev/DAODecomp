extern "C" void __cdecl _invalid_parameter_noinfo();
class HostilityRow { public: void Clear(); ~HostilityRow() { Clear(); } };
namespace ECBase { template<class T> class ECDynArray { public: void RemoveAt(unsigned int); }; }
namespace std { template<class T> class vector { public:
 int unk0; T* first; T* last; static T s_default;
 void resize(unsigned int);
 __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 __forceinline T& at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
 __forceinline T& operator[](unsigned int i) { if (i < size()) return at(i); return s_default; }
}; }
class GroupHostility { public: std::vector<HostilityRow*>* hostility; void ClearHostility(); };
// FUNCTION: 0x0064BE80
void GroupHostility::ClearHostility() {
 if (hostility) {
  int count; if (!hostility->first) count = 0; else count = hostility->last - hostility->first;
  for (int i = count - 1; i >= 0; --i) {
   HostilityRow* row = (*hostility)[i];
   if (row) delete row;
   ((ECBase::ECDynArray<unsigned int>*)hostility)->RemoveAt(i);
  }
  ((std::vector<unsigned int>*)hostility)->resize(0);
 }
}
