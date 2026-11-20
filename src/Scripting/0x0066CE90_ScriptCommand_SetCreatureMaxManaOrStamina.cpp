#include <windows.h>
class CVirtualMachine { public: int StackPopObject(unsigned int*); int StackPopInteger(int*); };
extern CVirtualMachine* g_pVirtualMachine;
class PropObj { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(float); };
extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperties { public:
 int unk0; PropObj** first; PropObj** last; int pad0[5]; unsigned char flag20;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 __forceinline PropObj*& Idx(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first+n); }
 __forceinline PropObj** At(unsigned int n) { if (!(n < size())) return &s_default; return &Idx(n); }
 static PropObj* s_default; PropObj** GetProperty(int);
};
class CCCreatureStats { public: int pad0[0x190/4]; CreatureProperties props; };
namespace SmartData { template<class T> class Attribute { public: T Get(); }; }
class CCCreature { public: int pad0[0x7c4/4]; SmartData::Attribute<CCCreatureStats*> attr; };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int SetCreatureMaxManaOrStamina(int,int); };
// FUNCTION: 0x0066CE90
int ScriptCommand::SetCreatureMaxManaOrStamina(int,int) {
 unsigned int id; int amount;
 if (!g_pVirtualMachine->StackPopObject(&id)) return -639;
 if (!g_pVirtualMachine->StackPopInteger(&amount)) return -639;
 CCCreature* c = g_clientExoApp->GetCreatureById(id);
 if (!c) return 0;
 if (!c->attr.Get()) return 0;
 float f = (float)amount;
 CCCreatureStats* r = c->attr.Get();
 CreatureProperties* p = &r->props;
 if (p->size() > 8 && *p->At(8) != 0) {
  PropObj** q = p->GetProperty(8); (*q)->vf10(f); return 0;
 }
 p->flag20 = 1; return 0;
}
