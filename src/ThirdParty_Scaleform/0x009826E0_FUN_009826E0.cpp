#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
  GASObject(int *, int) throw();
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
  int pad18[6];
  void FUN_009CB2C0(int **, GASValue *);
};
struct GASObjectValue : GASValue {
  GASValue *FUN_00982B90(GASObject *);
};
struct FUN_00982C80 {
  void *Run(int *);
};
struct State {
  GASObject *object;
  int pad[2];
  void FUN_00980BA0(void *, unsigned char);
  void FUN_00980C30(unsigned char);
};
template <class T, class U> class GASPrototype : public T {
public:
  State unk30;
  State unk3C;
  int unk48;
  GASPrototype(int **, int, int *) throw();
  virtual ~GASPrototype() throw();
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *,
                                     void *, void *);
class GASEnvironment;
// Initializes prototype state and installs its object value.
// FUNCTION: 0x009826E0
template <>
GASPrototype<GASObject, GASEnvironment>::GASPrototype(int **context, int arg,
                                                      int *value) throw()
    : GASObject((int *)context, arg) {
  unk30.FUN_00980BA0(0, 2);
  unk30.FUN_00980C30(1);
  unk3C.FUN_00980BA0(0, 2);
  unk3C.FUN_00980C30(1);
  unk48 = 0;
  GASObjectValue temp;
  ((FUN_00982C80 *)&temp)->Run(value);
  FUN_009CB2C0(context, &temp);
  if (temp.type >= 5)
    temp.FUN_00983360();
  int **c = context;
  char *object = (char *)unk30.object;
  context = (int **)((char *)object + 0x10);
  void *name = (char *)*c + 0x11c;
  *(unsigned char *)&arg = 3;
  DispatchFn &method =
      *(DispatchFn *)(*(char **)((char *)object + 0x10) + 0x30);
  method((GASObjectInterface *volatile &)context, c, name,
         temp.FUN_00982B90(this), &arg);
  if (temp.type >= 5)
    temp.FUN_00983360();
}
