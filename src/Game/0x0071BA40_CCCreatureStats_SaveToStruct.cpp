#include "CreatureProperty.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
    template<> class vector<unsigned int> {
        public: unsigned int size() const;
    };
}
namespace ECBase {
    template<class T> class ECDynArray {
        public:
        int pad;
        T* first;
        T* last;
        T* end;
        static T s_default;
        unsigned int inline_size() const {
            return first == 0 ? 0 : (unsigned int)(last-first);
        }
        T& operator[](unsigned int n) {
            if (!(n < inline_size())) _invalid_parameter_noinfo();
            return *(first+n);
        }
        __forceinline T* Ptr(unsigned int n) {
            if(n < inline_size()) return &(*this)[n];
            return &s_default;
        }
    };
}
class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
    public:
    int pad10[5];
    CreatureProperty** GetProperty(unsigned);
    void WriteToSave(void*,bool);
    __forceinline float value(unsigned i) {
        return !(i < this->inline_size()) || !*Ptr(i) ? 0.0f : (*GetProperty(i))->GetCurrent();
    }
    __forceinline float inline_value(unsigned i) {
        return !(i < this->inline_size()) || !*Ptr(i) ? 0.0f : (*Ptr(i))->GetCurrent();
    }
};
namespace Gff4 {
    class BlockRef {
        public: void* a;
        int b,c;
        bool HasField(unsigned);
        void* GetStructFieldRef(void*,unsigned);
        void ResizeList(unsigned);
        void SetListElementDword(int,int*);
    };
}
class CCCreature {
    public: char pad[0x7d4];
    unsigned char charType;
};
class CreatureAbilities {
    public: void SaveQuickbars(void*);
};
class CCCreatureStats {
    public:
    char pad[0x5c];
    CCCreature* creature;
    char pad1[0xf8-0x60];
    ECBase::ECDynArray<int> activeModalAbilities;
    char pad2[0x150-0x108];
    ECBase::ECDynArray<unsigned> talents[4];
    CreatureProperties properties;
    CreatureAbilities* creatureAbilities;
    int appliedStyleCondition;
    static unsigned char s_abilityListEnabled[4];
    static unsigned s_abilityListFieldIds[4];
    void ApplyPassive(unsigned,int,bool);
    void SetCurrent(unsigned,float,int);
    void SaveToStruct(Gff4::BlockRef*);
};
// FUNCTION: 0x0071BA40
void CCCreatureStats::SaveToStruct(Gff4::BlockRef* builder) {
    float a=properties.value(7), b=properties.value(8);
    ECBase::ECDynArray<unsigned>* p=talents;
    int n=4;
    do {
        for(unsigned i=0;i<((std::vector<unsigned>*)p)->size();++i) {
            ApplyPassive(*p->Ptr(i),appliedStyleCondition,false);
            ApplyPassive(*p->Ptr(i),255,true);
        }
        ++p;
    }
    while(--n);
    properties.WriteToSave(builder,creature->charType==1);
    for(unsigned j=0;j<4;++j) if(s_abilityListEnabled[j]) {
        Gff4::BlockRef ref;
        builder->GetStructFieldRef(&ref,s_abilityListFieldIds[j]);
        ECBase::ECDynArray<unsigned>* list=&talents[j];
        if(ref.a) {
            ref.ResizeList(list->inline_size());
            for(unsigned i=0;i<((std::vector<unsigned>*)list)->size();++i) ref.SetListElementDword(i,(int*)list->Ptr(i));
        }
    }
    if(builder->HasField(0x4054)) {
        Gff4::BlockRef ref;
        builder->GetStructFieldRef(&ref,0x4054);
        if(ref.a) {
            unsigned count=activeModalAbilities.inline_size();
            ref.ResizeList(count);
            for(unsigned i=0;i<count;++i) ref.SetListElementDword(i,activeModalAbilities.Ptr(i));
        }
    }
    if(creature && creatureAbilities) creatureAbilities->SaveQuickbars(builder);
    p=talents;
    n=4;
    do {
        for(unsigned i=0;i<((std::vector<unsigned>*)p)->size();++i) {
            ApplyPassive(*p->Ptr(i),255,false);
            ApplyPassive(*p->Ptr(i),appliedStyleCondition,true);
        }
        ++p;
    }
    while(--n);
    if(a!=properties.inline_value(7)) SetCurrent(7,a,1);
    if(b!=properties.inline_value(8)) SetCurrent(8,b,1);
}
