#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
    template<class T> struct vector<T, allocator<T> > {
        int pad;
        T* first;
        T* last;
        unsigned size();
        __forceinline unsigned Size() const {
            return first ? (unsigned)(last-first) : 0;
        }
        __forceinline T& operator[](unsigned i) {
            if(!(i < Size())) _invalid_parameter_noinfo();
            return first[i];
        }
    };
}
namespace Math {
    struct Vector4f {
        float x,y,z,w;
    };
}
namespace ECBase {
    template<class T> struct ECDynArray : std::vector<T> {
        static T s_default;
        __forceinline T& At(unsigned i) {
            unsigned count = Size();
            if(i < count) return std::vector<T>::operator[](i);
            return s_default;
        }
    };
    template<> struct ECDynArray<Math::Vector4f> {
        int pad;
        unsigned count;
        Math::Vector4f* At(unsigned);
    };
}
namespace Gff4 {
    struct Block;
    struct BlockRef {
        Block* block;
        unsigned unk4, unk8;
        void* GetStructFieldRef(BlockRef*,unsigned);
        void ResizeList(unsigned);
        void SetListElementDword(int,int*);
        void SetListElementFloat(unsigned,float*);
        void SetListUInt8(unsigned,unsigned char*);
        void SetListElementVector4(unsigned,const void*);
        void SetListElementVector3(unsigned,const float*);
        void SetListElementString(int,void*);
    };
}
class CResGFF {
    public: int AddStructField(int*,void*,const char*,unsigned);
    int AddList(void*,void*,const char*);
    int AddListElement(int*,void*,unsigned);
    int WriteFieldBYTE(void*,unsigned char,const char*);
    int WriteFieldINT(void*,int,const char*);
    int WriteFieldDWORD(void*,unsigned,const char*);
    int WriteFieldFLOAT(void*,float,const char*);
    int WriteFieldCExoString(void*,const ECBase::ECString&,const char*);
};
class CDataArrays {
    public: virtual ~CDataArrays();
    ECBase::ECDynArray<int>* integers;
    ECBase::ECDynArray<float>* floats;
    ECBase::ECDynArray<int>* flags;
    ECBase::ECDynArray<unsigned>* objects;
    ECBase::ECDynArray<ECBase::ECString>* strings;
    ECBase::ECDynArray<Math::Vector4f>* vectors;
    ECBase::ECDynArray<Math::Vector4f>* quaternions;
    void WriteToSave(CResGFF*,unsigned,Gff4::BlockRef*);
};
// FUNCTION: 0x00A5AA60
void CDataArrays::WriteToSave(CResGFF* res, unsigned parent, Gff4::BlockRef* block) {
    // Keep serialization working storage together to preserve its stack layout.
    struct {
        int field;
        unsigned char unk4, unk5, unk6, byteValue;
        int unk8;
        Gff4::BlockRef floats, quaternions, integers, vectors, objects, strings, flags;
    }
    temporary;
    char list[20];
    int element;
    if (block->block) {
        block->GetStructFieldRef(&temporary.integers,0x4101);
        ECBase::ECDynArray<int>* pa = integers;
        if (temporary.integers.block) {
            unsigned n = pa && pa->first ? pa->last-pa->first : 0;
            temporary.integers.ResizeList(n);
            for(unsigned i=0;i<n;++i) {
                int* v = &pa->At(i);
                temporary.integers.SetListElementDword(i,v);
            }
        }
        block->GetStructFieldRef(&temporary.floats,0x4102);
        ECBase::ECDynArray<float>* pb = floats;
        if (temporary.floats.block) {
            unsigned n = pb && pb->first ? pb->last-pb->first : 0;
            temporary.floats.ResizeList(n);
            for(unsigned i=0;i<n;++i) {
                float* v = &pb->At(i);
                temporary.floats.SetListElementFloat(i,v);
            }
        }
        block->GetStructFieldRef(&temporary.flags,0x4103);
        ECBase::ECDynArray<int>* pc = flags;
        if (temporary.flags.block) {
            unsigned n = pc && pc->first ? pc->last-pc->first : 0;
            temporary.flags.ResizeList(n);
            for(unsigned i=0;i<n;++i) {
                int* v = &pc->At(i);
                temporary.byteValue=(unsigned char)*v;
                temporary.flags.SetListUInt8(i,&temporary.byteValue);
            }
        }
        block->GetStructFieldRef(&temporary.objects,0x4104);
        ECBase::ECDynArray<unsigned>* pd = objects;
        if (temporary.objects.block) {
            unsigned n = pd && pd->first ? pd->last-pd->first : 0;
            temporary.objects.ResizeList(n);
            for(unsigned i=0;i<n;++i) {
                unsigned* v = &pd->At(i);
                temporary.objects.SetListElementDword(i,(int*)v);
            }
        }
        block->GetStructFieldRef(&temporary.quaternions,0x4107);
        ECBase::ECDynArray<Math::Vector4f>* pe=quaternions;
        if(temporary.quaternions.block) {
            unsigned n=pe ? pe->count : 0;
            temporary.quaternions.ResizeList(n);
            for(unsigned i=0;i<n;++i) temporary.quaternions.SetListElementVector4(i,pe->At(i));
        }
        block->GetStructFieldRef(&temporary.vectors,0x4106);
        ECBase::ECDynArray<Math::Vector4f>* pf=vectors;
        if(temporary.vectors.block) {
            unsigned n=pf ? pf->count : 0;
            temporary.vectors.ResizeList(n);
            for(unsigned i=0;i<n;++i) temporary.vectors.SetListElementVector3(i,(float*)pf->At(i));
        }
        block->GetStructFieldRef(&temporary.strings,0x4105);
        unsigned n;
        ECBase::ECDynArray<ECBase::ECString>* pg=strings;
        if(temporary.strings.block) {
            if(pg) n=pg->Size();
            else n=0;
            temporary.strings.ResizeList(n);
            for(unsigned i=0;i<n;++i) {
                ECBase::ECString* v = &pg->At(i);
                temporary.strings.SetListElementString(i,v);
            }
        }
    }
    else if(res) {
        res->AddStructField(&temporary.field,(void*)parent,"DataArray",0);
        {
            ECBase::ECDynArray<int>* p=flags;
            if(p->first && (unsigned)(p->last-p->first) > 0) {
                res->AddList(list,&temporary.field,"BoolList");
                for(unsigned i=0;i<p->size();++i) {
                    res->AddListElement(&element,list,0x3434);
                    int* v = &p->At(i);
                    res->WriteFieldBYTE(&element,*v,"Value");
                }
            }
        }
        {
            ECBase::ECDynArray<float>* p=floats;
            if(p->first && (unsigned)(p->last-p->first) > 0) {
                res->AddList(list,&temporary.field,"FloatList");
                for(unsigned i=0;i<p->size();++i) {
                    res->AddListElement(&element,list,0x3434);
                    float* v = &p->At(i);
                    res->WriteFieldFLOAT(&element,*v,"Value");
                }
            }
        }
        {
            ECBase::ECDynArray<int>* p=integers;
            if(p->first && (unsigned)(p->last-p->first) > 0) {
                res->AddList(list,&temporary.field,"IntList");
                for(unsigned i=0;i<p->size();++i) {
                    res->AddListElement(&element,list,0x3434);
                    int* v = &p->At(i);
                    res->WriteFieldINT(&element,*v,"Value");
                }
            }
        }
        {
            ECBase::ECDynArray<unsigned>* p=objects;
            if(p->first && (unsigned)(p->last-p->first) > 0) {
                res->AddList(list,&temporary.field,"ObjectList");
                for(unsigned i=0;i<p->size();++i) {
                    res->AddListElement(&element,list,0x3434);
                    unsigned* v = &p->At(i);
                    res->WriteFieldDWORD(&element,*v,"Value");
                }
            }
        }
        {
            ECBase::ECDynArray<Math::Vector4f>* p=quaternions;
            if(p->count > 0) {
                res->AddList(list,&temporary.field,"QuatList");
                for(unsigned i=0;i<p->count;++i) {
                    res->AddListElement(&element,list,0x3434);
                    res->WriteFieldFLOAT(&element,p->At(i)->x,"x");
                    res->WriteFieldFLOAT(&element,p->At(i)->y,"y");
                    res->WriteFieldFLOAT(&element,p->At(i)->z,"z");
                    res->WriteFieldFLOAT(&element,p->At(i)->w,"w");
                }
            }
        }
        {
            ECBase::ECDynArray<ECBase::ECString>* p=strings;
            if(p->first && (unsigned)(p->last-p->first) > 0) {
                res->AddList(list,&temporary.field,"StringList");
                for(unsigned i=0;i<p->size();++i) {
                    res->AddListElement(&element,list,0x3434);
                    ECBase::ECString* v = &p->At(i);
                    res->WriteFieldCExoString(&element,*v,"Value");
                }
            }
        }
        {
            ECBase::ECDynArray<Math::Vector4f>* p=vectors;
            if(p->count > 0) {
                res->AddList(list,&temporary.field,"VectorList");
                for(unsigned i=0;i<p->count;++i) {
                    res->AddListElement(&element,list,0x3434);
                    res->WriteFieldFLOAT(&element,p->At(i)->x,"x");
                    res->WriteFieldFLOAT(&element,p->At(i)->y,"y");
                    res->WriteFieldFLOAT(&element,p->At(i)->z,"z");
                }
            }
        }
    }
}
