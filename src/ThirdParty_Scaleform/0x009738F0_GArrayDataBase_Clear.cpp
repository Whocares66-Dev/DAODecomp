class GMemory { public: static void __stdcall Free(void*); };
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void Clear(); };
// FUNCTION: 0x009738F0
template<class T> void GArrayDataBase<T>::Clear() {
 unsigned c = capacity; unsigned f = c >> 30; size = 0;
if (!(f ? (((unsigned char)(f >> 1) & 1) && ((c & 0x3fffffff) > 0) || (f & 1)) : false)) { capacity = c & 0xc0000000; if(data) GMemory::Free(data); data = 0; } else { if(data) GMemory::Free(data); }
}
template struct GArrayDataBase<int>;
