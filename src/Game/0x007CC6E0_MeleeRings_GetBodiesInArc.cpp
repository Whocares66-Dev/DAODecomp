extern "C" void _invalid_parameter_noinfo();
class MeleeRing { public: void GetBodiesInArc(void*, float, float); };
namespace std { template<class T> struct vector { void* _Myfirstiter; T* first; T* last; T* end;
__forceinline unsigned size() const { unsigned n=0; if (first) n=(unsigned)(last-first); return n; }
__forceinline T& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
}; }
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
class MeleeRings { public: std::vector<MeleeRing*> rings;
__forceinline MeleeRing*& At(unsigned i) { if (rings.size() > i) return rings[i]; return ECBase::ECDynArray<MeleeRing*>::s_default; }
void GetBodiesInArc(void*,float,float,unsigned); };
// FUNCTION: 0x007CC6E0
void MeleeRings::GetBodiesInArc(void* out, float start, float end, unsigned ringIndex) { if (rings.size() > ringIndex) At(ringIndex)->GetBodiesInArc(out,start,end); }


