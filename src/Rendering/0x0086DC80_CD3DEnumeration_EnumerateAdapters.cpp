#include <d3d9.h>
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
 void* proxy; T* first; T* last; T* end;
 vector(unsigned int);
 void _Tidy(bool);
 void push_back(const T&);
 bool empty();
 ~vector() { _Tidy(false); }
};
template<> struct vector<void*> {
 void* proxy; void** first; void** last; void** end;
 void _Tidy() throw();
 ~vector() throw() { _Tidy(); }
};
template<> struct vector<unsigned int> {
 void* proxy; unsigned int* first; unsigned int* last; unsigned int* end;
 vector(unsigned int);
 void _Tidy(bool);
 void push_back(const unsigned int&);
 ~vector() throw() { ((vector<void*>*)this)->_Tidy(); }
};
template<class T, class U, class P> void __cdecl _Sort(T,T,U,P);
}
class Core { public: template<class T> int VectorIndexOf(T*); };
struct DisplayModeLess { char x; };
class D3DDeviceInfo;
class D3DAdapterInfo {
public:
 unsigned int AdapterOrdinal;
 D3DADAPTER_IDENTIFIER9 identifier;
 std::vector<D3DDISPLAYMODE> modes;
 std::vector<D3DDeviceInfo*> devices;
 D3DAdapterInfo(): modes(0), devices(0) {}
 ~D3DAdapterInfo();
};
class CD3DEnumeration {
public:
 IDirect3D9* m_pD3D; unsigned int unk4;
 int pad8[(0x40-8)/4];
 unsigned int unk40,unk44,unk48,unk4c,unk50,unk54,unk58;
 std::vector<D3DAdapterInfo*> list5c;
 void ClearAdapterInfoList();
 int EnumerateDevices(D3DAdapterInfo*, void*);
 int EnumerateAdapters(IDirect3D9*, unsigned int);
};
// FUNCTION: 0x0086DC80
int CD3DEnumeration::EnumerateAdapters(IDirect3D9* d3d, unsigned int p2)
{
 m_pD3D = d3d; unk4 = p2;
 ClearAdapterInfoList();
 std::vector<unsigned int> formats(0);
 unsigned int count = d3d->GetAdapterCount();
 for (unsigned int adapter = 0; adapter < count; ++adapter) {
  unsigned int a = adapter;
  D3DAdapterInfo* info = new D3DAdapterInfo;
  D3DAdapterInfo* stored = info;
  if (!info) return 0x8007000e;
  info->AdapterOrdinal = a;
  d3d->GetAdapterIdentifier(a, 0, &info->identifier);
  formats._Tidy(false);
  unsigned int modeCount = d3d->GetAdapterModeCount(a, D3DFMT_X8R8G8B8);
  for (unsigned int i = 0; i < modeCount; ++i) {
   D3DDISPLAYMODE mode;
   d3d->EnumAdapterModes(adapter, D3DFMT_X8R8G8B8, i, &mode);
   if (mode.Width >= unk40 && mode.Height >= unk48 && mode.Width <= unk44 && mode.Height <= unk4c && mode.RefreshRate >= unk50 && mode.RefreshRate <= unk54) {
    info->modes.push_back(mode);
    if (((Core*)&formats)->VectorIndexOf((unsigned int*)&mode.Format) == -1) formats.push_back((unsigned int&)mode.Format);
   }
  }
  D3DDISPLAYMODE current;
  d3d->GetAdapterDisplayMode(adapter, &current);
  if (((Core*)&formats)->VectorIndexOf((unsigned int*)&current.Format) == -1) formats.push_back((unsigned int&)current.Format);
  DisplayModeLess less;
  D3DDISPLAYMODE* last = info->modes.last;
  less.x = 0;
  if (info->modes.first > last) _invalid_parameter_noinfo();
  D3DDISPLAYMODE* first = info->modes.first;
  if (first > info->modes.last) _invalid_parameter_noinfo();
  std::_Sort(first,last,last-first,less);
  if (EnumerateDevices(info, &formats) >= 0) {
   if (!info->devices.empty()) {
    list5c.push_back(stored);
   } else delete info;
  } else delete info;
 }
 return 0;
}
