#include <intrin.h>
namespace std {
    class wstring {
        public: wstring();
        ~wstring();
        char data[28];
    };
} namespace ECBase {
    class ECString : public std::wstring {
        public: bool operator==(const ECString&);
    };
} class Stub {
    public: int GetDword_0x0();
};
namespace EngineServices {
    Stub* GetBuildVersion();
} namespace Gff4 {
    class BlockRef {
        public: void* a;
        int b,c;
        void SetInt32(unsigned,void*);
        void SetUInt32(unsigned,void*);
        void SetStringById(unsigned,void*);
        ECBase::ECString GetStringById(unsigned, const std::wstring&);
        BlockRef* GetStructListField(BlockRef*,unsigned);
        BlockRef* GetStructListElement(BlockRef*,unsigned);
        BlockRef* GetStructFieldRef(BlockRef*,unsigned);
        unsigned GetListCount();
        void ResizeList(unsigned);
        void SetListUInt8(unsigned,unsigned char*);
    };
} void* operator new(unsigned int);
void operator delete(void*);
class Service {
    public: virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void*,unsigned);
    virtual unsigned vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual Service* vf3C();
};
Service* FUN_0041E250();
struct Achievement {
    char pad0[0xd4];
    ECBase::ECString text;
    char padF0[0x10e-0xf0];
    unsigned char unk10E,unk10F;
    int unk110;
    unsigned unk114;
    char pad118[0xc];
};
namespace ECBase {
    template<class T> class ECDynArray {
        public: T* first;
        T* last;
        static T s_default;
        __forceinline unsigned size() const {
            if (!first) return (unsigned)first;
            return (unsigned)(last-first);
        } __forceinline T& operator[](const unsigned& i) {
            if (!first || i>=size()) return s_default;
            // Preserve the original reload of the array storage after the bounds check.
            _ReadWriteBarrier();
            return first[i];
        }
    };
} class OnlineFeatures {
    public: bool SaveProfile(Gff4::BlockRef*, ECBase::ECString*);
    char pad[0x6ef4];
    ECBase::ECDynArray<Achievement> achievements;
};
// FUNCTION: 0x0047C410
bool OnlineFeatures::SaveProfile(Gff4::BlockRef* profile, ECBase::ECString* name) {
    if (profile->a) {
        unsigned value=0;
        if (EngineServices::GetBuildVersion()) value=EngineServices::GetBuildVersion()->GetDword_0x0();
        profile->SetInt32(0x6590,&value);
        profile->SetStringById(0x6592,name);
        Gff4::BlockRef list;
        profile->GetStructListField(&list,0x6593);
        if (list.a) {
            for (unsigned i=0;i<list.GetListCount();++i) {
                Gff4::BlockRef item;
                list.GetStructListElement(&item,i);
                if (item.a) {
                    ECBase::ECString str=item.GetStringById(0x6594,std::wstring());
                    if (str==*name) {
                        item.SetStringById(0x6594,name);
                        Gff4::BlockRef data;
                        if (FUN_0041E250() && FUN_0041E250()->vf3C()) {
                            unsigned n=FUN_0041E250()->vf3C()->vf1C();
                            unsigned char* bytes=(unsigned char*)operator new(n);
                            FUN_0041E250()->vf3C()->vf18(bytes,n);
                            if (n > 0) {
                                item.GetStructFieldRef(&data,0x6595);
                                if (data.a) {
                                    data.ResizeList(n);
                                    for(unsigned j=0;j<n;++j) data.SetListUInt8(j,bytes+j);
                                }
                            }        if(bytes) operator delete(bytes);
                        }       Gff4::BlockRef ach;
                        item.GetStructListField(&ach,0x6596);
                        if (ach.a) {
                            ach.ResizeList(achievements.size());
                            for(value=0;;) {
                                unsigned j=value;
                                if (j>=achievements.size()) break;
                                ach.GetStructListElement(&data,j);
                                if(data.a) {
                                    data.SetUInt32(0x6597,&value);
                                    value=achievements[j].unk10F;
                                    data.SetUInt32(0x6598,&value);
                                    value=achievements[j].unk10E;
                                    data.SetUInt32(0x6599,&value);
                                    value=achievements[j].unk114;
                                    data.SetUInt32(0x659a,&value);
                                    data.SetStringById(0x659b,&achievements[j].text);
                                } value=j+1;
                            }
                        }       return true;
                    }
                }
            }
        }
    }  return false;
}
