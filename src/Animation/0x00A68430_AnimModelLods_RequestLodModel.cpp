#include "Multithreading/SynchSafePointer.h"
// Candidate for 0x00A68430 AnimModelLods::RequestLodModel

namespace std
{
class wstring
{
  public:
    int pad0[7];
    wstring(const wchar_t *s);
    ~wstring();
};

template <class T> class vector
{
  public:
    int pad[4];
    bool operator!=(const vector &other) const;
};
} // namespace std

namespace Multithreading
{
}

class Core
{
  public:
    template <class T> void *VectorAtOrEmpty(unsigned int index);
};

class LodRange : public Core
{
  public:
    int unk0;
    std::wstring *volatile begin;
    std::wstring *end;
    int unk12;
    unsigned size() const
    {
        unsigned count = 0;
        std::wstring *p = begin;
        if (p)
            count = end - p;
        return count;
    }
};

class AnimModelLod
{
  public:
    AnimModelLod(std::wstring *name, int a, int b, int c, int d);
    AnimModelLod(void *models, Multithreading::SynchSafePointer<int> morph, bool p3, int p4, int p5, int p6, int p7);
    char pad0[0x18];
    unsigned int flags;
    int unk1c;
};

namespace GraphicsStructures
{
class Object
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual Multithreading::SynchSafePointer<int> *GetMorphSafePointer();
};
} // namespace GraphicsStructures
class AnimModelBase;
class AnimModelLods
{
  public:
    char pad0[4];
    AnimModelBase *currentModel;
    char pad1[0x2c];
    LodRange lodRanges[4];
    std::vector<unsigned int> vecB[4];
    int ownerLodLevel;
    AnimModelLod *lodSlots[4];
    void RequestLodModel(int level, int role, int a, int b, int c, int d);
};

// FUNCTION: 0x00A68430
void AnimModelLods::RequestLodModel(int level, int role, int a, int b, int c, int d)
{
    if (level == -1)
        return;
    if (lodSlots[level] == 0)
    {
        LodRange *r = &lodRanges[level];
        if (r->size() > 1)
        {
            if (vecB[level] != vecB[ownerLodLevel])
            {
                GraphicsStructures::Object *src =
                    currentModel ? (GraphicsStructures::Object *)((char *)currentModel - 8) : 0;
                bool gt = level > 1;
                Multithreading::SynchSafePointer<int> local(0);
                lodSlots[level] = new AnimModelLod(r, *(src ? src->GetMorphSafePointer() : &local), gt, b, c, d, a);
            }
            else
            {
                ownerLodLevel = level;
                return;
            }
        }
        else if (r->size())
        {
            if (vecB[level] != vecB[ownerLodLevel])
            {
                lodSlots[level] = new AnimModelLod((std::wstring *)r->VectorAtOrEmpty<std::wstring>(0), b, c, d, a);
            }
            else
            {
                ownerLodLevel = level;
                return;
            }
        }
    }
    if (lodSlots[level] != 0)
    {
        lodSlots[level]->flags |= 1u << (role);
    }
}
