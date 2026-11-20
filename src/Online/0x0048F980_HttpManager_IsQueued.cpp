extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class ECString { public: int pad[7]; bool operator==(const ECString&); };
struct OnlineRec40A { char unk0; char pad1[3]; int unk4; ECString unk8; ECString unk24; };
template<class T> class ECDynArray {
public:
 virtual void unk0();
 T* first; T* last; T* end;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 __forceinline T& ElementAt(unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first+n); }
 __forceinline T& operator[](unsigned n);
};
}
extern ECBase::OnlineRec40A g_emptyOnlineRec40A;
template<class T> __forceinline T& ECBase::ECDynArray<T>::operator[](unsigned n) { if (n < size()) return ElementAt(n); return g_emptyOnlineRec40A; }
class HttpManager { public: char pad0[0x54]; ECBase::ECDynArray<ECBase::OnlineRec40A> queue; bool IsQueued(void* request); };
// FUNCTION: 0x0048F980
bool HttpManager::IsQueued(void* request) {
 ECBase::OnlineRec40A& r = *(ECBase::OnlineRec40A*)request;
 bool result = false;
 int count = queue.size();
 for (int i=0; i<count; ++i) {
  if (queue[i].unk4 == r.unk4 && queue[i].unk24 == r.unk24 && queue[i].unk8 == r.unk8 && queue[i].unk0 == r.unk0) { result = true; break; }
 }
 return result;
}
