void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first; T* last; T* end; int unkC;
 static T s_default;
 __forceinline unsigned size() const { if (first == 0) return 0; return last-first; }
 __forceinline T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return vec_at(i); return s_default; }
};
class ECString { public: int unk0; bool operator==(const ECString& other); };
}
class CCSoundObject { public: int pad0[0xb8/4]; ECBase::ECString tag; void SetActive(bool); };
class CClientExoApp { public: CCSoundObject* GetSoundObjectById(unsigned); };
extern CClientExoApp* g_clientExoApp;
class CCArea { public: int pad0[0x694/4]; ECBase::ECDynArray<unsigned> objectIds; unsigned char ActivateSoundByTag(const ECBase::ECString& tag, bool active); };
// FUNCTION: 0x0067C230
unsigned char CCArea::ActivateSoundByTag(const ECBase::ECString& tag, bool active) {
 bool found=false;
 unsigned count=objectIds.size();
 for(unsigned i=0; i<count; ++i) {
  CCSoundObject* obj=g_clientExoApp->GetSoundObjectById(objectIds[i]);
  if(obj && obj->tag==tag) { obj->SetActive(active); found=true; }
 }
 return found;
}
