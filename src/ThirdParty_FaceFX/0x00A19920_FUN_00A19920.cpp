namespace OC3Ent { namespace Face {
void __cdecl FxFree(void*, unsigned);
class FxBone { public: FxBone(); virtual ~FxBone(); virtual void v1(); virtual void v2(); virtual void Serialize(void*) volatile; int pad[0xb]; };
}}
using OC3Ent::Face::FxBone;
struct FaceFXObject { int unk0; int mode; unsigned short FUN_00A0F520(const char*, unsigned, unsigned short); void FUN_00A0E350(unsigned*); void FUN_00A0E3C0(float*); };
struct FxBoneRec;
void FUN_00A19440(FxBoneRec*, FxBoneRec*);
template<class T> struct FxArray { T* data; unsigned capacity, size; void FUN_00A194F0(unsigned); void FUN_00A195D0(const FxBoneRec&); FaceFXObject* FUN_00A19710(FaceFXObject*); };
struct FxBoneRec { int pad[16]; unsigned unk40; float unk44; float unk48; int tail[3]; FxBoneRec(const FxBone&); ~FxBoneRec(); };
template<class T> __forceinline T Exchange(T& a, T b) { T old=a; a=b; return old; }
struct Master { int unk0; FxArray<FxBoneRec> bones; };
// Serializes a master bone list using its archive version.
// FUNCTION: 0x00A19920
FaceFXObject* FUN_00A19920(FaceFXObject* archive, Master* master) {
 unsigned short version=archive->FUN_00A0F520("FxMasterBoneList",1,2);
 if (version < 2) {
  if (archive->mode == 0 || archive->mode == 1) {
   FxArray<FxBoneRec>& a=master->bones;
   FxBoneRec* p=Exchange(a.data,(FxBoneRec*)0); unsigned cap=Exchange(a.capacity,0u); unsigned size=Exchange(a.size,0u);
   FUN_00A19440(p,p+size); OC3Ent::Face::FxFree(p,cap*0x58);
   unsigned count=0; archive->FUN_00A0E350(&count); a.FUN_00A194F0(count);
   for(unsigned i=0;i<count;++i) {
    FxBone bone; ((volatile FxBone*)&bone)->Serialize(archive); FxBoneRec rec(bone);
    unsigned value; archive->FUN_00A0E350(&value); rec.unk40=value;
    if(version>=1) { float value; archive->FUN_00A0E3C0(&value); rec.unk44=value; }
    a.FUN_00A195D0(rec);
   }
  }
 } else master->bones.FUN_00A19710(archive);
 return archive;
}



