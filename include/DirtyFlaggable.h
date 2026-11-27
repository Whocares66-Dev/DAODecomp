#pragma once

namespace Core {
struct VectorBase {
  template <class T> void VectorRemoveValue(T *value);
};
} // namespace Core

class DirtyFlaggable {
public:
  virtual ~DirtyFlaggable(); // slot 0, 0x00798060
  virtual void vf04() {}
  static Core::VectorBase s_registry;
  bool dirty;
};
