#define Decide() Decide(void*, void*, void*, int*)
#include "../../include/ILayoutPolicy.h"
#undef Decide

// Only the redundant base declaration belongs in the compatibility namespace.
// Restore the consolidated base name before the derived class is declared.
namespace FixedHeader {
#define CFixedPolicy ILayoutPolicy; } class CFixedPolicy
#include "CFixedPolicy.h"
#undef CFixedPolicy

#define ILayoutPolicy CameraLayoutPolicyBase
#include "CCameraFixedPolicy.h"
#undef ILayoutPolicy

#define ILayoutPolicy IndoorLayoutPolicyBase
#define AABB IndoorAABB
#include "EC/IndoorStreamPolicy.h"
#undef AABB
#undef ILayoutPolicy

static __forceinline CFixedPolicy* CreateFixedPolicy(int value)
{
 CFixedPolicy* policy = new CFixedPolicy;
 if (policy) policy->unk8 = value;
 return policy;
}

// From src/World/0x005CBA70_ILayoutPolicy_Create.cpp
// FUNCTION: 0x005CBA70
void* __cdecl ILayoutPolicy::Create(int kind, ...)
{
 CCameraFixedPolicy* camera = NULL;
 void* result = NULL;
 va_list ap;
 va_start(ap, kind);
 switch (kind) {
 case 5: result = CreateFixedPolicy(7); break;
 case 0: result = CreateFixedPolicy(va_arg(ap, int)); break;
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

// From src/World/0x005D3F70_ILayoutPolicy_ILayoutPolicy.cpp
// FUNCTION: 0x005D3F70
ILayoutPolicy::~ILayoutPolicy() {}
