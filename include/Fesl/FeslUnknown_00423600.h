#pragma once

namespace Fesl {

class FeslUnknown_004235B0Listener;

// Abstract notification source at vftable 0x00AE1C00.
class FeslUnknown_00423600 {
public:
  virtual __forceinline ~FeslUnknown_00423600() {
  } // 0x00423600 (scalar deleting)
  virtual int GetValue() const = 0;
  virtual void FUN_00423500(int value, int arg) = 0;
  virtual void FUN_00423550(FeslUnknown_004235B0Listener *listener,
                            int arg) = 0;
  virtual void FUN_00423580(FeslUnknown_004235B0Listener *listener) = 0;
};

} // namespace Fesl
