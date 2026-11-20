struct UnknownArchive { unsigned short FUN_00A0F520(const char*, int, int); };
struct UnknownParameters { int* volatile unk0; volatile unsigned unk4, unk8; };
UnknownArchive* FUN_00A09630(UnknownArchive*, void*);
UnknownArchive* FUN_00A118E0(UnknownArchive*, UnknownParameters*);
int FUN_00A10230(void*);
namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxObject { public: virtual ~FxObject(); void vfunction4(void*); int unk04; };
class FxFaceGraphNodeLink : public FxObject { public:
 int unk08, unk0C, unk10, unk14;
 UnknownParameters unk18;
 void vfunction4(void*);
};
// Serializes the link and clears its parameters when the link function is absent.
// FUNCTION: 0x00A13080
void FxFaceGraphNodeLink::vfunction4(void* p) {
 FxObject::vfunction4(p);
 UnknownArchive* archive = (UnknownArchive*)p;
 archive->FUN_00A0F520("FxFaceGraphNodeLink",0,0);
 FUN_00A118E0(FUN_00A09630(FUN_00A09630(archive,&unk08),&unk10),&unk18);
 unk14 = FUN_00A10230(&unk10);
 if (!unk14) {
  UnknownParameters* __restrict params = &unk18;
  int* data = params->unk0;
  params->unk0 = 0;
  unsigned size = params->unk4;
  params->unk4 = 0;
  params->unk8 = 0;
  FxFree(data,size*4);
 }
}
} }


