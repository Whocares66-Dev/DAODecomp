extern "C" void __cdecl _invalid_parameter_noinfo();

class Core {
public:
  template <class T> void VectorClear(bool release);
};

struct ResolutionEntry {
  int d[3];
};

namespace std {
template <class T> struct vector {
  int pad;
  T *first;
  T *last;
  T *end;
  vector(const vector &o);
  ~vector() { _Tidy(); }
  void _Tidy() throw();
  void push_back(const T &v);
  static T s_default;
  unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
  __forceinline T &ElementAt(unsigned i) {
    if (!(i < size()))
      _invalid_parameter_noinfo();
    T *p = first;
    return p[i];
  }
  __forceinline T *ElementPointer(unsigned i) {
    if (!(i < size()))
      _invalid_parameter_noinfo();
    return first + i;
  }
  __forceinline T &at(unsigned i) {
    if (first && i < size())
      return *ElementPointer(i);
    return s_default;
  }
  __forceinline T &atOff(unsigned i, unsigned off) { return at(i); }

  T &operator[](unsigned i) { return first[i]; }
};
template <> struct vector<unsigned int> {
  int pad;
  unsigned *first;
  unsigned *last;
  unsigned *end;
  void _Tidy(bool built);
  void push_back(const unsigned &v);
};
template <> struct vector<ResolutionEntry> {
  int pad;
  ResolutionEntry *first;
  ResolutionEntry *last;
  ResolutionEntry *end;
  __declspec(noalias) void push_back(const ResolutionEntry &v);
  void VectorClear(char c);
};
} // namespace std
typedef std::vector<unsigned int> UIntVec;
typedef std::vector<ResolutionEntry> BindingVec;

struct D3DDeviceCombo {
  char pad0[0x24];
  std::vector<void *> multisample;
};

struct D3DDeviceInfo {
  char pad0[0x138];
  std::vector<D3DDeviceCombo *> combos;
};

#include <d3d9.h>

struct D3DAdapterInfo {
  int ordinal;
  char pad4[0x450 - 4];
  std::vector<D3DDISPLAYMODE> modes;
  std::vector<D3DDeviceInfo *> devices;
};

struct CD3DEnumeration {
  char pad0[0x5c];
  std::vector<D3DAdapterInfo *> adapters;
};

struct DriverCaps {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual unsigned int v5();
};
struct D3DGraphicsDriver {
#define V4(n)                                                                  \
  virtual void a##n();                                                         \
  virtual void b##n();                                                         \
  virtual void c##n();                                                         \
  virtual void d##n();
  V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) virtual void e1();
  virtual void e2();
  virtual DriverCaps *GetCaps();
  char pad[0x128];
  int *adapterOrdinal;
};

namespace Graphics {

class ExternalDeviceCaps {
public:
  virtual ~ExternalDeviceCaps();
  ExternalDeviceCaps();
  UIntVec levels;
  BindingVec resolutions;
  unsigned unk24;
};

class GraphicsDriverManager {
public:
  GraphicsDriverManager() {}
  virtual ~GraphicsDriverManager();
  virtual void AcquireGraphicsDriver() = 0;
  virtual void ReleaseDriver() = 0;
  virtual bool Initialize() = 0;
  virtual void Shutdown();
  virtual void vf14() = 0;
  virtual void DestroyDriver() = 0;
  virtual void GetCurrentDriver() = 0;
  virtual ExternalDeviceCaps *BuildExternalDeviceCaps();
  virtual void vf24();
  ExternalDeviceCaps caps;
  int direct3D9;
  int capabilitiesManager;
};

} // namespace Graphics

namespace D3DDriver {

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
  D3DGraphicsDriverManager();
  virtual void GetEnumeration();
  virtual void ApplyCreationParameterDefaults();
  virtual void ModeSatisfiesRequest();
  virtual void ScoreModeAgainstRequest();
  virtual void FitCreationParametersToMode();
  virtual void ResetDevice();
  virtual void FindClosestDisplayResolution();
  virtual void FindBestCreationParameters();
  virtual ~D3DGraphicsDriverManager();
  virtual void AcquireGraphicsDriver();
  virtual void ReleaseDriver();
  virtual bool Initialize();
  virtual void Shutdown();
  virtual void vf14();
  virtual void DestroyDriver();
  virtual void GetCurrentDriver();
  virtual Graphics::ExternalDeviceCaps *BuildExternalDeviceCaps();
  virtual void vf24();
  bool initialized;
  CD3DEnumeration *enumeration;
  D3DGraphicsDriver *driver;
  int driverRefCount;
  int bestAdapterIndex;
  int bestDeviceIndex;
  int bestComboIndex;
  int pad50[15];
  unsigned int videoMemoryMiB;
};

// FUNCTION: 0x008678E0
Graphics::ExternalDeviceCaps *
D3DGraphicsDriverManager::BuildExternalDeviceCaps() {
  Graphics::ExternalDeviceCaps *c = &caps;
  c->levels._Tidy(false);
  ((Core *)&c->resolutions)->VectorClear<ResolutionEntry>(false);
  c->unk24 = 0;
  caps.unk24 = driver->GetCaps()->v5();
  if (enumeration != 0) {
    for (unsigned ai = 0; ai < enumeration->adapters.size(); ai++) {
      int *adapterOrdinal = driver->adapterOrdinal;
      if (*adapterOrdinal == enumeration->adapters.at(ai)->ordinal) {
        unsigned n = enumeration->adapters.at(ai)->modes.size();
        unsigned off = 0;
        for (unsigned j = 0; j < n; j++) {
          ResolutionEntry b;
          b.d[0] = enumeration->adapters.at(ai)->modes.atOff(j, off).Width;
          b.d[1] = enumeration->adapters.at(ai)->modes.atOff(j, off).Height;
          b.d[2] =
              enumeration->adapters.at(ai)->modes.atOff(j, off).RefreshRate;
          caps.resolutions.push_back(b);
          off += 16;
        }
      }
    }
    std::vector<void *> ms(enumeration->adapters.at(bestAdapterIndex)
                               ->devices.at(bestDeviceIndex)
                               ->combos.at(bestComboIndex)
                               ->multisample);
    for (unsigned i = 0; i < ms.size(); i++) {
      switch ((unsigned)ms.at(i)) {
#define CASE(n)                                                                \
  case n: {                                                                    \
    unsigned v = n;                                                            \
    caps.levels.push_back(v);                                                  \
    break;                                                                     \
  }
        CASE(0)
        CASE(2) CASE(3) CASE(4) CASE(5) CASE(6) CASE(7) CASE(8) CASE(9) CASE(10)
            CASE(11) CASE(12) CASE(13) CASE(14) CASE(15) CASE(16)
      }
    }
  }
  return c;
}

} // namespace D3DDriver
