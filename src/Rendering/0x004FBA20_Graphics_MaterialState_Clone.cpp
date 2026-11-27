#include "Graphics/MaterialBuilderTemp.h" // verified class header (tools/adopt.py)
#include "Stub.h"
namespace std {
template <class A, class B> struct pair {
  A first;
  B second;
};
template <class T> struct vector {
  int pad[4];
  vector &assign_return_this(const vector &other);
  vector &operator=(const vector &other);
};
} // namespace std

namespace Multithreading {
template <class T> struct SynchSafePointer {
  int pad;
  void MakeWeak();
};
} // namespace Multithreading

namespace General {
struct SafePointer {
  void *Assign(void *target);
};
} // namespace General

namespace D3DDriver {
struct D3DGraphicsDriverManager {
  virtual void vf00();
  virtual void vf04();
  virtual void vf08();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void *GetDevice();
  static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver

namespace Graphics {
struct DeviceStatePair {
  unsigned first;
  unsigned second;
};

struct MaterialSamplerState;

struct MaterialState {
  char pad0[8];
  unsigned nameStorage[7]; // VC8 string storage; this unit only passes it by
                           // reference.
  int pad1;
  std::vector<std::pair<int, int> > deviceStates;
  std::vector<MaterialSamplerState> samplerStates;
  char pad2[0x14];
  Multithreading::SynchSafePointer<int> safePtr;
  char pad3[0x3c];

  MaterialState(void *device, int flag);
  void Clone(void *out);
};
} // namespace Graphics

// FUNCTION: 0x004FBA20
void Graphics::MaterialState::Clone(void *out) {
  D3DDriver::D3DGraphicsDriverManager *mgr =
      D3DDriver::D3DGraphicsDriverManager::Get();
  void *device = mgr->GetDevice();
  MaterialState *copy = new MaterialState(device, 1);
  ((General::SafePointer *)out)->Assign(copy);
  ((MaterialBuilderTemp *)((Stub *)out)->GetDword_0x0())
      ->SetName(*reinterpret_cast<const ECBase::ECString *>(nameStorage));
  ((std::vector<std::pair<int, int> > *)((char *)((Stub *)out)->GetDword_0x0() +
                                         0x28))
      ->operator=(deviceStates);
  ((std::vector<MaterialSamplerState> *)((char *)((Stub *)out)->GetDword_0x0() +
                                         0x38))
      ->assign_return_this(samplerStates);
  ((Multithreading::SynchSafePointer<int>
        *)((char *)((Stub *)out)->GetDword_0x0() + 0x5c))
      ->MakeWeak();
}
