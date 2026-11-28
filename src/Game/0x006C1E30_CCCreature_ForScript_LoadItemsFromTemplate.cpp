#include "ItemLocation.h"
extern "C" void _ReadBarrier();
#include "CResRef.h"
#pragma intrinsic(_ReadBarrier)
class CAppearance;
class CCItem
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void ForScript_DestroyObject(int);
};
// Candidate for 0x006C1E30 CCCreature::ForScript_LoadItemsFromTemplate. Check:
// python tools/daocheck.py <this file>

class CResGFF
{
  public:
    virtual ~CResGFF();
    int GetRootStruct(unsigned int *structHandle);
};

class CExoGFF : public CResGFF
{
  public:
    CExoGFF(const CResRef &name, unsigned short resType);
    virtual ~CExoGFF();
    int pad0[(0x5c - 4) / 4];
    volatile int field5C;
    int pad60[(0xd8 - 0x60) / 4];
};

class Equipment : public ItemLocation
{
};
class Inventory : public ItemLocation
{
};

namespace SmartData
{
template <class T> class Attribute
{
  public:
    T Get();
    int pad0[4];
};
} // namespace SmartData

namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T &operator[](unsigned i)
    {
        T *p = first + i;
        _ReadBarrier();
        return *p;
    }
    int allocator;
    T *first;
    T *last;
    T *end;
};
} // namespace std

class CCCreature
{
  public:
    void ForScript_LoadItemsFromTemplate(ECBase::ECString *resref, volatile int param_2);
    void LoadEquipItemList(void *gff, void *handle, int replace);
    void SetAppearance(CAppearance *app, int a, int b, int c);

    int pad0[0x7b0 / 4];
    CAppearance *volatile appearance; // 0x7b0
    volatile bool modelBuildAllowed;  // 0x7b4
    char pad1[0xbe0 - 0x7b5];
    SmartData::Attribute<Equipment *> equipment; // 0xbe0
    SmartData::Attribute<Inventory *> inventory; // 0xbf0
};

// FUNCTION: 0x006C1E30
void CCCreature::ForScript_LoadItemsFromTemplate(ECBase::ECString *resref, volatile int param_2)
{

    CExoGFF *gff = new CExoGFF(*resref, 0x7eb);

    int loaded = gff->field5C;
    if (loaded != 0)
    {
        bool bVar1 = modelBuildAllowed;
        modelBuildAllowed = false;
        std::vector<CCItem *> v(0);
        equipment.Get()->AppendItemsTo(&v);
        for (unsigned int i = 0; i < v.size(); ++i)
        {
            v[i]->ForScript_DestroyObject(0);
        }
        int inv = param_2;
        if ((unsigned char)inv)
        {
            std::vector<CCItem *> w(0);
            inventory.Get()->AppendItemsTo(&w);
            for (unsigned int i = 0; i < w.size(); ++i)
            {
                w[i]->ForScript_DestroyObject(0);
            }
        }
        unsigned int root;
        gff->GetRootStruct(&root);
        LoadEquipItemList(gff, &root, inv);
        modelBuildAllowed = bVar1;
        CAppearance *app = appearance;
        SetAppearance(app, 0, 0, 1);
    }
    delete gff;
}
