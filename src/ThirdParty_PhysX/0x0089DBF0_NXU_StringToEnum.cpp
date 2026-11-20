#include <string.h>
namespace NXU { bool StringToEnum(char*, int*); }
// FUNCTION: 0x0089DBF0
bool NXU::StringToEnum(char* name, int* value) {
 bool result = false;
 if (name) {
  if (!_stricmp(name,"NX_CM_AVERAGE")) { *value=0; result=true; }
  else if (!_stricmp(name,"NX_CM_MIN")) { *value=1; result=true; }
  else if (!_stricmp(name,"NX_CM_MULTIPLY")) { *value=2; result=true; }
  else if (!_stricmp(name,"NX_CM_MAX")) { *value=3; result=true; }
 }
 return result;
}
