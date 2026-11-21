#include <string.h>
class CNetLayerInternal {
public:
 char pad0[0x44]; int localAddressesFilled; int localAddressCount; char pad1[4]; unsigned int localAddresses[511];
 int FillLocalAddressList(int kind);
 int IsLocalAddress(int kind, void* address, int unused);
};
// FUNCTION: 0x00A40F90
int CNetLayerInternal::IsLocalAddress(int kind, void* address, int unused) {
 __assume(address != 0);
 if (kind == 1) {
  if (!localAddressesFilled) { FillLocalAddressList(1); if (!localAddressesFilled) return 0; }
  for (int i=0; i<localAddressCount; ++i) {
   if (memcmp(address, &localAddresses[i*4], 4)==0) return 1;
  }
 }
 return 0;
}
