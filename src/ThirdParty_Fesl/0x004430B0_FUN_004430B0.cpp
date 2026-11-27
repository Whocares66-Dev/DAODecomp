struct FeslList;
struct FeslListNode {
  int a, b, c;
  void ZeroDwords_0_4_8();
};
struct FeslList {
  virtual ~FeslList() throw();
  char unk04, unk05;
  short unk06;
  int unk08, unk0C, unk10, unk14, unk18, unk1C;
  FeslListNode unk20;
  FeslList() throw() {
    unk20.ZeroDwords_0_4_8();
    unk10 = 0;
    unk08 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk0C = 0;
  }
  void FUN_004428E0();
  void *FUN_00442A80(int);
  void *FUN_00442B40(int);
};
struct FeslListFirst : FeslList {
  virtual ~FeslListFirst() throw();
};
struct FeslListDerived : FeslList {
  virtual ~FeslListDerived() throw();
};
struct Fesl_Buffer {
  char pad[0x34];
  Fesl_Buffer *Reset();
};
struct FeslStream {
  virtual ~FeslStream() throw();
  Fesl_Buffer buffer;
  int unk38, unk3C;
  FeslStream() throw() {
    buffer.Reset();
    unk38 = 0;
    unk3C = 0;
  }
};
struct FeslObject {
  virtual ~FeslObject() throw();
  FeslListFirst list;
  int unk30;
  char unk34;
  char pad35[0x83];
  int unkB8, unkBC;
  FeslStream stream;
  FeslListDerived list2;
  FeslObject(int) throw();
};
// Initializes two lists and a stream.
// FUNCTION: 0x004430B0
FeslObject::FeslObject(int) throw() {
  FeslList *__restrict a = &list;
  FeslList *__restrict b = &list2;
  a->FUN_004428E0();
  a->unk04 = 0;
  a->unk05 = 0;
  a->unk10 = 10;
  a->unk1C = (int)a->FUN_00442A80(10);
  a->unk0C = 10;
  b->FUN_004428E0();
  b->unk04 = 0;
  b->unk05 = 0;
  b->unk10 = 5;
  b->unk1C = (int)b->FUN_00442B40(5);
  b->unk0C = 5;
  unk30 = 0;
  unk34 = 0;
  unkB8 = 0;
  unkBC = 0;
}
