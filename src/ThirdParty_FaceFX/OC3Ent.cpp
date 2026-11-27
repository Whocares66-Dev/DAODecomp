// From src/ThirdParty_FaceFX/0x00A09FF0_OC3Ent_Face_FxLoadFromMemory.cpp
namespace OC3Ent {
namespace Face {
class FxArchiveStoreMemoryNoCopy;
class FxObject;
bool __cdecl FxLoadFromMemory(FxObject *, unsigned, unsigned *, int, float);
} // namespace Face
} // namespace OC3Ent
OC3Ent::Face::FxArchiveStoreMemoryNoCopy *__cdecl FUN_00A1C490(unsigned,
                                                               unsigned *);
struct FUN_00A0DE30;
void __fastcall FUN_00A0F8E0(FUN_00A0DE30 *);
void __fastcall FUN_00A0FDA0(FUN_00A0DE30 *);
struct FaceFXStandIn_00A0DE80 {
  void FUN_00A0DE80(int, float);
};
struct FUN_00A0DE30 {
  int unk00, unk04, unk08;
  unsigned char unk0C;
  int pad10[13];
  FUN_00A0DE30(OC3Ent::Face::FxArchiveStoreMemoryNoCopy *, int, int);
  ~FUN_00A0DE30() { FUN_00A0FDA0(this); }
};
namespace OC3Ent {
namespace Face {
class FxObject {
public:
  virtual void f0();
  virtual void f4();
  virtual void f8();
  virtual void fC(FUN_00A0DE30 &);
};
// FUNCTION: 0x00A09FF0
bool __cdecl FxLoadFromMemory(FxObject *obj, unsigned size, unsigned *data,
                              int a, float b) {
  if (size) {
    FUN_00A0DE30 archive(FUN_00A1C490(size, data), 0, 0);
    FUN_00A0F8E0(&archive);
    if (archive.unk0C) {
      ((FaceFXStandIn_00A0DE80 *)&archive)->FUN_00A0DE80(a, b);
      obj->fC(archive);
      return true;
    }
  }
  return false;
}
} // namespace Face
} // namespace OC3Ent
