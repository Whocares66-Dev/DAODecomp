extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Gff4 {
class Block;

class BlockRef {
public:
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    bool HasField(unsigned int id);
    void* GetGenericListField(void* out, unsigned int id);
    void* GetGenericListElement(void* out, unsigned int index);
    unsigned int GetListCount();
    BlockRef* ResolveStruct(BlockRef* out);
    unsigned short GetUInt16(int fieldId, short* defaultValue);
};
}

namespace std {
template <class T>
struct vector {
    unsigned int size();
    int pad[4];
};
}

class CreatureProperty {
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
    virtual void vf48(Gff4::BlockRef* ref);
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    int unkC;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first+n); }
    __forceinline T* Ptr(unsigned int n) { if (n < size()) return &(*this)[n]; return &s_default; }
    static T s_default;
};
}

class CreatureProperties {
public:
    void Load(Gff4::BlockRef* saveStruct, bool isHero);
    ECBase::ECDynArray<CreatureProperty*> properties;
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
};

struct ListElem {
    unsigned int tag;
    Gff4::BlockRef ref;
};

// FUNCTION: 0x00795E30
void CreatureProperties::Load(Gff4::BlockRef* saveStruct, bool isHero)
{
    unsigned int count; struct Locals { int def; ListElem e; Gff4::BlockRef sub; Gff4::BlockRef list; Gff4::BlockRef tmp; }; __declspec(align(8)) Locals v;
    saveStruct->GetGenericListField(&v.list, 0x3fde);
    v.e.tag = 0;
    v.sub.block = 0;
    v.sub.unk4 = 0;
    v.sub.offset = 0;
    count = v.list.GetListCount();
    unsigned int i = 0;
    if (i < count) {
        do {
            unsigned int* p = (unsigned int*)v.list.GetGenericListElement(&v.e.ref.unk4, i);
            v.e.tag = p[0];
            v.e.ref.block = (Gff4::Block*)p[1];
            if (v.e.tag != 0) {
                v.sub = *((Gff4::BlockRef*)&v.e)->ResolveStruct(&v.tmp);
                if (v.sub.block != 0) {
                    v.def = 0xffff;
                    unsigned short idx = v.sub.GetUInt16(0x3fe1, (short*)&v.def);
                    if (idx < ((std::vector<unsigned int>*)this)->size()) {
                        CreatureProperty** slot = properties.Ptr(idx);
                        (*slot)->vf48(&v.sub);
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    if (saveStruct->HasField(0x3fdf)) {

        v.list = *(Gff4::BlockRef*)saveStruct->GetGenericListField(&v.tmp, 0x3fdf);
        count = v.list.GetListCount();
        i = 0;
        if (i < count) {
            do {
                unsigned int* p = (unsigned int*)v.list.GetGenericListElement(&v.e.ref.unk4, i);
                v.e.tag = p[0];
                v.e.ref.block = (Gff4::Block*)p[1];
                if (v.e.tag != 0) {
                    v.sub = *((Gff4::BlockRef*)&v.e)->ResolveStruct(&v.tmp);
                    if (v.sub.block != 0) {
                        v.def = 0xffff;
                        unsigned short idx = v.sub.GetUInt16(0x3fe1, (short*)&v.def);
                        unsigned int hn = (heroicProperties.first == 0) ? 0 : (unsigned int)(heroicProperties.last - heroicProperties.first);
                        if (idx < hn) {
                            CreatureProperty** slot = heroicProperties.Ptr(idx);
                            (*slot)->vf48(&v.sub);
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
    if (saveStruct->HasField(0x3fe0) && isHero == true) {

        v.list = *(Gff4::BlockRef*)saveStruct->GetGenericListField(&v.tmp, 0x3fe0);
        count = v.list.GetListCount();
        i = 0;
        if (i < count) {
            do {
                unsigned int* p = (unsigned int*)v.list.GetGenericListElement(&v.e.ref.unk4, i);
                v.e.tag = p[0];
                v.e.ref.block = (Gff4::Block*)p[1];
                if (v.e.tag != 0) {
                    v.sub = *((Gff4::BlockRef*)&v.e)->ResolveStruct(&v.tmp);
                    if (v.sub.block != 0) {
                        v.def = 0xffff;
                        unsigned short idx = v.sub.GetUInt16(0x3fe1, (short*)&v.def);
                        unsigned int pn = (s_partyProperties.first == 0) ? 0 : (unsigned int)(s_partyProperties.last - s_partyProperties.first);
                        if (idx < pn) {
                            CreatureProperty** slot = s_partyProperties.Ptr(idx);
                            (*slot)->vf48(&v.sub);
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
}
