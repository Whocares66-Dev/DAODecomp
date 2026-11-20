#include <d3d9.h>
namespace D3DDriver { struct D3DStateChange; }
namespace std {
template<class T> struct vector {
 int pad[4];
 vector(unsigned int);
 ~vector();
 void FUN_0087EA20(unsigned int);
};
}
namespace D3DDriver {
struct StreamSlot { int a,b,c; };
class D3DDeviceStateBlock {
public:
 int pad[0x2fd4/4];
 StreamSlot slots[16];
 int tail[(0x30d8-0x3094)/4];
 D3DDeviceStateBlock();
 __forceinline D3DDeviceStateBlock(int) {
  int* p = &slots[0].a; for (int i=15; i>=0; --i) { p[0]=0; p[1]=0; p[2]=0; p+=3; }
  this->D3DDeviceStateBlock::D3DDeviceStateBlock();
 }
};
class D3DStateStamps { public: int pad[(0x719c-0x61c4)/4]; D3DStateStamps(); };
class D3DStateCache {
public:
 IDirect3DDevice9* device;
 D3DDeviceStateBlock first;
 D3DDeviceStateBlock second;
 std::vector<D3DStateChange> stateChanges;
 D3DStateStamps stamps;
 int counter719c;
 D3DStateCache();
};
}
// FUNCTION: 0x0086E920
D3DDriver::D3DStateCache::D3DStateCache() : device(0), first(0), second(0), stateChanges(0) {
 counter719c=0;
 stateChanges.FUN_0087EA20(0x400);
}


