#include <stdarg.h>
#include <stddef.h>
class ILayoutPolicy {
public:
 ILayoutPolicy() : unk4(0) {}
 virtual ~ILayoutPolicy();
 virtual void Decide() = 0;
 int unk4;
 static void* __cdecl Create(int kind, ...);
};
class CFixedPolicy : public ILayoutPolicy {
public:
 CFixedPolicy(int v) : value(v) {}
 virtual ~CFixedPolicy();
 virtual void Decide();
 int value;
};
class CCameraFixedPolicy : public ILayoutPolicy {
public:
 CCameraFixedPolicy();
 virtual void Decide();
 void AddThreshold(int, float);
 char pad8[16];
};
namespace EC {
class IndoorStreamPolicy {
public:
 IndoorStreamPolicy(float, float);
 char pad0[20];
};
}
// FUNCTION: 0x005CBA70
void* __cdecl ILayoutPolicy::Create(int kind, ...)
{
 CCameraFixedPolicy* camera = NULL;
 void* result = NULL;
 va_list ap;
 va_start(ap, kind);
 switch (kind) {
 case 5: result = new CFixedPolicy(7); break;
 case 0: result = new CFixedPolicy(va_arg(ap, int)); break;
 case 2: {
  int count = va_arg(ap, int);
  if (count) {
   camera = new CCameraFixedPolicy;
   do {
    int value = va_arg(ap, int);
    --count;
    float distance = (float)va_arg(ap, double);
    camera->AddThreshold(value, distance);
   } while (count);
   result = camera;
  }
  break;
 }
 case 4: {
  float nearD = (float)va_arg(ap, double);
  float farD = (float)va_arg(ap, double);
  result = new EC::IndoorStreamPolicy(nearD, farD);
  break;
 }
 }
 va_end(ap);
 return result;
}
