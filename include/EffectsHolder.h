#pragma once
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Gff4/TypeWord.h"
namespace Gff4 { class Template { public: void AddField(unsigned int, TypeWord); }; }
class CGameEffect { public: int GetAnimationPriority(); bool IsSync(); unsigned int GetDword_0x34(); static unsigned int __cdecl DefineSaveStruct(void*); };
class Stub { public: CGameEffect* GetDword_0x0(); };
class EffectList : public Stub { public:
 void CollectEffectsMatchingPattern(void*, void*);
 unsigned int GetEffectFlags();
 void CollectMatchingEffects(void*, int, unsigned char, int, int, int, int);
};
namespace std { template<class T> class vector { public:
 vector(unsigned int); void _Tidy() throw(); ~vector() throw() { _Tidy(); } bool empty(); unsigned int size();
 int unk0; T* first; T* last; T* end;
 T& operator[](unsigned int i) { unsigned int n = first == 0 ? 0 : (unsigned int)(last-first); if (!(i<n)) _ReadWriteBarrier(); else _ReadWriteBarrier(); return first[i]; }
}; }
class EffectMatcher { public:
 typedef bool (__stdcall *Predicate)(CGameEffect*, int);
 typedef bool (*Fn)(void*);
 static bool __stdcall DurationTypeIs(CGameEffect*, int);
 static bool IsSync(void*); static void TypeIs(); static void EngineFlagIs(); static void InvalidWordIs(); static void AbilityIs();
 void* fn; int arg; bool flag;
 EffectMatcher() {} 
 EffectMatcher(Predicate test, int type, bool inverted) : fn((void*)test), arg(type), flag(inverted) {}
};
struct EffectMatchRule { void* fn; int value; bool flag; };
class EffectMatcherVector : public std::vector<void*> { public:
 EffectMatcherVector(unsigned int); EffectMatcherVector(EffectMatcher::Fn, int, bool);
 void PushBack(EffectMatcher*); void PushBack(const EffectMatcher&); void PushBack(EffectMatchRule*);
};
class EffectsHolder { public:
 virtual ~EffectsHolder();
 virtual EffectList* vf04(); virtual EffectList* vf08(); virtual unsigned int GetDefaultEffectFlags();

 static bool TryStartEffectAnimation(EffectsHolder*, CGameEffect*);
 unsigned int GetTopEffectAnimation(); int GetTopEffectAnimationPriority(); bool HasSimulateDeath(bool);
 void RemoveMatchingEffects(EffectMatcherVector*, bool); void RemoveSyncEffects();
 static unsigned char __cdecl ShouldStartEffectVisual(void*, void*); static bool HasEffectListField(void*);
 unsigned int GetEffectsFlags(); static void __cdecl AddEffectListField(void*, void*);
 void CollectMatchingEffects(void*, int, int, int, int, int); void CollectEffects(void*, EffectMatcherVector*, bool); void GetAbilityEffects(void*);
 unsigned char notify; bool immediate;
};
