extern unsigned int DAT_00c33ae4;
void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
class ScopedLock { public: ScopedLock(void*, bool); ~ScopedLock(); bool Lock(int); int pad[2]; };
}
struct Core {
 template<class T> unsigned int VectorIndexOf(T* value);
 int unk0; unsigned int* first; unsigned int* last; unsigned int* end;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 unsigned int& operator[](unsigned int i) { if (i < size()) return vec_at(i); return DAT_00c33ae4; }
 unsigned int& vec_at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
template<int N> class ChunkPool {
public:
 void Release(unsigned int* value);
 int pad0[4]; Core records; unsigned int usedCount; int mutex;
};
// FUNCTION: 0x006C37F0
template<int N> void ChunkPool<N>::Release(unsigned int* value) {
 Multithreading::ScopedLock lock(&mutex, false);
 lock.Lock(-1);
 unsigned int idx = records.VectorIndexOf(value);
 if (idx == (unsigned int)-1) return;
 if (idx >= usedCount) return;
 --usedCount;
 records[idx] = records[usedCount];
 records[usedCount] = *value;
 *value = 0;
}
template void ChunkPool<160>::Release(unsigned int*);
