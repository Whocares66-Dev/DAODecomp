extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector { void push_back(const T&); };
}
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* first; T* last; T* end;
 static T s_default;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 T* At(unsigned i) { if(i < size()) return &(*this)[i]; return &s_default; }
};
}
class CGameEffect {
public:
 int pad0[8]; int id; int effectType; int durationType; int pad2C[5]; int creatorId; int abilityId; int invalid;
};
class EffectList {
public:
 CGameEffect* topAnimationEffect;
 ECBase::ECDynArray<CGameEffect*> effects;
 void CollectMatchingEffects(std::vector<CGameEffect*>* outEffects,int type,unsigned char includeInvalid,int creator,int field44,int effectId,int durationType);
};
// FUNCTION: 0x00A64950
void EffectList::CollectMatchingEffects(std::vector<CGameEffect*>* outEffects,int type,unsigned char includeInvalid,int creator,int field44,int effectId,int durationType) {
 for(unsigned i=0;i<effects.size();++i) {
  CGameEffect* e=*effects.At(i);
  if(e) {
   bool ok=true;
   ok &= includeInvalid==1 || e->invalid==0;
   ok &= type==0 || e->effectType==type;
   ok &= creator==-1 || e->creatorId==creator;
   ok &= field44==0 || e->abilityId==field44;
   ok &= effectId==-1 || e->id==effectId;
   ok &= durationType==0 || e->durationType==durationType;
   if(ok) outEffects->push_back(*effects.At(i));
  }
 }
}

