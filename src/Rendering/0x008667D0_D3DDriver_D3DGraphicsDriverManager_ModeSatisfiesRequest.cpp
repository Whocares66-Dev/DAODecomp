#include <d3d9.h>
#include "Graphics/GraphicsDriverManager.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<> struct vector<D3DDISPLAYMODE> {
 typedef D3DDISPLAYMODE T; int unk0; T* begin; T* end;
 static T s_default;
 __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
 __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
 __forceinline T& operator[](unsigned i) { if (begin && i < size()) return ElementAt(i); return s_default; }
};
template<> struct vector<D3DMULTISAMPLE_TYPE> {
 typedef D3DMULTISAMPLE_TYPE T; int unk0; T* begin; T* end; T* cap;
 static T s_default;
 __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
 __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
 __forceinline T& operator[](unsigned i) { if (begin && i < size()) return ElementAt(i); return s_default; }
};
template<> struct vector<D3DFORMAT> {
 typedef D3DFORMAT T; int unk0; T* begin; T* end; T* cap;
 static T s_default;
 __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
 __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
 __forceinline T& operator[](unsigned i) { if (begin && i < size()) return ElementAt(i); return s_default; }
};
}
namespace ECBase { template<class T> struct ECDynArray {
 int unk0; T* begin; T* end; T* cap; static T s_default;
 __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
 __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return begin[i]; }
 __forceinline T& operator[](unsigned i) { if (begin && i < size()) return ElementAt(i); return s_default; }
}; }
template<class T> struct StackReference { const T& value; StackReference(const T& v) : value(v) {} };
namespace Core { template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key); }
struct D3DAdapterInfo { int pad0[0x450/4]; std::vector<D3DDISPLAYMODE> modes; };
struct D3DDeviceInfo { UINT AdapterOrdinal; D3DDEVTYPE DeviceType; D3DCAPS9 Caps; };
struct D3DDeviceCombo {
 int deviceType, adapter; D3DFORMAT backFmt, depthFmt; int windowed;
 std::vector<D3DFORMAT> depth; std::vector<D3DMULTISAMPLE_TYPE> samples;
 ECBase::ECDynArray<unsigned> quality; int pad44[8];
 D3DAdapterInfo* device; D3DDeviceInfo* caps;
};
class CD3DEnumeration;
namespace D3DDriver {
int GetFormatDepthBits(int);
unsigned GetFormatStencilBits(unsigned);
class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
 virtual CD3DEnumeration* GetEnumeration(bool);
 virtual bool ApplyCreationParameterDefaults(int*, int*, int*);
 virtual bool ModeSatisfiesRequest(D3DDeviceCombo*, int*, int*);
};
// FUNCTION: 0x008667D0
bool D3DGraphicsDriverManager::ModeSatisfiesRequest(D3DDeviceCombo* combo, int* request, int* options)
{
 if (options[0] == 1 && combo->deviceType != request[0]) return false;
 if (options[1] == 1 && combo->adapter != request[1]) return false;
 if (options[2] == 1 && combo->windowed != request[12]) return false;
 if (options[3] == 1 && combo->backFmt != request[2]) return false;
 if (options[4] == 1 && (request[3] & 0x40) && !(combo->caps->Caps.DevCaps & 0x10000)) return false;
 if (options[5] == 1 && request[12] == 0) {
  unsigned count = combo->device->modes.size(); unsigned i = 0;
  if (count > 0) {
   do {
    D3DDISPLAYMODE m = combo->device->modes[i];
    if (m.Format == combo->backFmt && m.Width == request[4] && m.Height == request[5]) goto sizeFound;
    ++i;
   } while (i < count);
  }
  return false;
 }
sizeFound:
 if (options[6] == 1 && combo->depthFmt != request[6]) return false;
 if (options[8] == 1) {
  unsigned count = combo->samples.size(); unsigned i = 0;
  if (count > 0) {
   do {
    D3DMULTISAMPLE_TYPE sample = combo->samples[i];
    unsigned quality = combo->quality[i];
    if (sample == request[8] && quality >= (unsigned)request[9]) goto samplesFound;
    ++i;
   } while (i < count);
  }
  return false;
 }
samplesFound:
 if (options[10] == 1 && options[11] == 1 && request[14] && Core::VectorContains((const std::vector<unsigned>&)combo->depth, StackReference<unsigned>((unsigned&)request[14]))) return false;
 if (options[10] == 1 && request[14]) {
  bool found = false; int bits = GetFormatDepthBits(request[14]);
  unsigned count = combo->depth.size(); unsigned i = 0;
  if (count > 0) { do { if (GetFormatDepthBits(combo->depth[i]) - bits == 0) found = true; ++i; } while (i < count); }
  if (!found) return false;
 }
 if (options[11] == 1 && request[14]) {
  bool found = false; unsigned bits = GetFormatStencilBits(request[14]);
  unsigned count = combo->depth.size(); unsigned i = 0;
  if (count > 0) { do { if (GetFormatStencilBits(combo->depth[i]) - bits == 0) found = true; ++i; } while (i < count); }
  if (!found) return false;
 }
 if (options[13] == 1) {
  unsigned count = combo->device->modes.size(); unsigned i = 0;
  if (count > 0) { do {
   D3DDISPLAYMODE m = combo->device->modes[i];
   if (m.Format == combo->backFmt && m.RefreshRate == (unsigned)request[16]) return true;
   ++i;
  } while (i < count); }
  return false;
 }
 return true;
}
}
