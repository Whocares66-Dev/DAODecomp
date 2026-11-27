#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
class GASObject;
struct FUN_00982B90 {
  GASValue *Run(GASObject *);
};
struct FUN_00982C80 {
  void *Run(int *);
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
  GASObject(int) throw();
  void FUN_009CB2C0(int **, GASValue *);
  void FUN_00920440(GASEnvironment *, GASObject *);
  int pad18[6];
};
class GASStageObject : public GASObject {
public:
  GASStageObject(int **context, int &arg) throw() : GASObject(0) {
    ((GASObject *)((char *)this + 0x10))
        ->FUN_00920440((GASEnvironment *)context, (GASObject *)arg);
  }
  virtual ~GASStageObject() throw();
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
  virtual bool vf13(GASEnvironment *, char *, GASValue *);
  virtual void vf18();
  virtual void vf19();
};
typedef void(__thiscall *DispatchFn)(GASObjectInterface *, int **, void *,
                                     void *, void *);
// Initializes the prototype and installs its object value.
// FUNCTION: 0x009BDEF0
template <>
GASPrototype<GASStageObject, GASEnvironment>::GASPrototype(int **context,
                                                           int arg,
                                                           int *value) throw()
    : GASStageObject(context, arg) {
  unk30.FUN_00980BA0(0, 2);
  unk30.FUN_00980C30(1);
  unk3C.FUN_00980BA0(0, 2);
  unk3C.FUN_00980C30(1);
  unk48 = 0;
  GASValue temp;
  ((FUN_00982C80 *)&temp)->Run(value);
  FUN_009CB2C0(context, &temp);
  if (temp.type >= 5)
    temp.FUN_00983360();
  GASObject *object = unk30.object;
  __assume(object != 0);
  GASObjectInterface *iface = static_cast<GASObjectInterface *>(object);
  char *name = (char *)*context + 0x11c;
  *(unsigned char *)&arg = 3;
  value = (int *)iface;
  DispatchFn *method = (DispatchFn *)(*(char **)iface + 0x30);
  (*method)((GASObjectInterface *)value, context, name,
            ((FUN_00982B90 *)&temp)->Run(this), &arg);
  if (temp.type >= 5)
    temp.FUN_00983360();
}
