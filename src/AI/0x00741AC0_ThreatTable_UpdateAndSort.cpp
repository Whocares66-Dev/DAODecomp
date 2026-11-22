#include <math.h>
#include <xmmintrin.h>
struct ThreatEntry { int id; volatile float a; float b; };
__declspec(align(16)) struct Vec4 { float x,y,z,w; };
class CCCreature { public: char pad[0x120]; Vec4 position; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector { int _Alval; T* volatile _Myfirst; T* _Mylast; T* _Myend; unsigned int size() const; };
template<class A,class B,class C,class D> void _Sort(A,B,C,D);
}
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
class ThreatTable {
public:
 struct EntryLess { bool value; EntryLess() : value(false) {} };
 std::vector<ThreatEntry> entries;
 static ThreatEntry s_outOfRangeEntry;
 __forceinline ThreatEntry* GetEntry(unsigned int i) { ThreatEntry* first=entries._Myfirst; unsigned int count=first ? (unsigned int)(entries._Mylast-first) : 0; if (i<count) return entries._Myfirst+i; return &s_outOfRangeEntry; }
 void UpdateAndSort(float amount,const Vec4* position);
};
extern const double DAT_00ADE210;
__forceinline float distance2(__m128 vec, double z) {
 Vec4 t; *(__m128*)&t = vec;
 float squared = (float)(t.x*t.x + t.y*t.y + z*z);
 return (float)sqrt(squared);
}
// FUNCTION: 0x00741AC0
void ThreatTable::UpdateAndSort(float amount,const Vec4* position) {
 static float s_proximityRange=60.0f, s_proximityMax=100.0f;
 const Vec4* volatile pos = position;
 float clamped;
 unsigned int i=0;
 if (entries.size()>0) {
  do {
   ThreatEntry* e=GetEntry(i);

   float v=e->a+amount;
   (volatile float&)clamped=(float)(v < DAT_00ADE210 ? 0.0 : v);
   e->a=(volatile float&)clamped;
   v=0.0f;
   unsigned int id=GetEntry(i)->id;
   CCCreature* creature=g_clientExoApp->GetCreatureById(id);
   if (creature) {
    __m128 d = _mm_sub_ps(*(__m128*)pos,*(__m128*)&creature->position);
    double z = 0.0;
    clamped = (float)(distance2(d,z) < DAT_00ADE210 ? 0.0 : distance2(d,z));
    if (clamped<s_proximityRange) v=((s_proximityRange-clamped)/s_proximityRange)*s_proximityMax;
   }
   e=GetEntry(i);
   (volatile float&)v=(float)(v < DAT_00ADE210 ? 0.0 : v);
   e->b=(volatile float&)v;
   ++i;
  } while (i<entries.size());
 }
 ThreatEntry* last=entries._Mylast;
 EntryLess pred;
 if (*(ThreatEntry**)&entries._Myfirst>last) _invalid_parameter_noinfo();
 ThreatEntry* first=entries._Myfirst;
 if (first>entries._Mylast) _invalid_parameter_noinfo();
 std::_Sort(first,last,last-first,pred);
}

