#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
template <class T> class GRefCountBase {
public:
  virtual ~GRefCountBase() throw();
  int pad[3];
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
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
  virtual bool vf13(GASEnvironment *, char *, GASValue *);
  virtual void vf15();
  int pad2[6];
};
class GASArrayObject : public GASObject {
public:
  int pad30[6];
  GASArrayObject(int **, int) throw();
  virtual ~GASArrayObject() throw();
};
struct FUN_00982B90 {
  GASValue *Run(GASObject *);
};
struct FUN_00982C80 {
  void *Run(int *);
};
struct State {
  void *object;
  int pad[2];
  void FUN_00980BA0(void *, unsigned char);
  void FUN_00980C30(unsigned char);
};
union Arg {
  GASValue *value;
  unsigned char type;
};
template <class T, class U> class GASPrototype : public T {
public:
  State unk48;
  State unk54;
  int unk60;
  GASPrototype(int **, int, int *) throw();
  virtual ~GASPrototype() throw();
  bool FUN_009C3800(int **, Arg);
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *,
                                     void *, void *);
class GASEnvironment;
struct Members {
  void *table;
  void FUN_00924580(int);
};
void __fastcall FUN_00980BF0(State *);
// Releases the interface table and the constructor references (inlined in the
// exe's scalar deleting destructor at 0x009B9110).
template <class T, class U> GASPrototype<T, U>::~GASPrototype() throw() {
  Members *p = (Members *)unk60;
  if (p) {
    p->FUN_00924580(0);
    if (p->table)
      GMemory::Free(p->table);
    GMemory::Free(p);
  }
  FUN_00980BF0(&unk54);
  FUN_00980BF0(&unk48);
}
// Initializes the array prototype and installs its object value.
// FUNCTION: 0x009B8980
template <>
GASPrototype<GASArrayObject, GASEnvironment>::GASPrototype(int **context,
                                                           int arg,
                                                           int *value) throw()
    : GASArrayObject(context, arg) {
  unk48.FUN_00980BA0(0, 2);
  unk48.FUN_00980C30(1);
  unk54.FUN_00980BA0(0, 2);
  unk54.FUN_00980C30(1);
  unk60 = 0;
  GASValue temp;
  ((FUN_00982C80 *)&temp)->Run(value);
  Arg a;
  a.value = &temp;
  FUN_009C3800(context, a);
  if (temp.type >= 5)
    temp.FUN_00983360();
  int **c = context;
  char *object = (char *)unk48.object;
  context = (int **)((char *)object + 0x10);
  void *name = (char *)*c + 0x11c;
  *(unsigned char *)&arg = 3;
  DispatchFn &method =
      *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
  method((GASObjectInterface *volatile &)context, c, name,
         ((FUN_00982B90 *)&temp)->Run(this), &arg);
  if (temp.type >= 5)
    temp.FUN_00983360();
}
