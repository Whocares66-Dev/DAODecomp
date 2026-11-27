#pragma once
// Provisional abstract base class in FESL (no RTTI; vftable 0x00AE5558, 3
// slots: slot 0 = scalar deleting destructor 0x00436EF0, slots 1-2 =
// _purecall). Lowest known method: non-deleting destructor 0x0041D1B0.
// Inherited by multiple FESL classes (e.g. vftables 0x00AE1A28, 0x00AE56FC,
// TitleParameters::unk1C4).

namespace Fesl {

class FeslUnknown_0041D1B0 {
public:
  virtual ~FeslUnknown_0041D1B0(); // slot 0, 0x00436EF0 (scalar deleting; body
                                   // 0x0041D1B0)
  virtual int vf04(void *output) = 0; // slot 1, _purecall
  virtual int vf08(void *input) = 0;  // slot 2, _purecall
};

typedef char Fesl__FeslUnknown_0041D1B0_size[sizeof(FeslUnknown_0041D1B0) == 0x4
                                                 ? 1
                                                 : -1];

} // namespace Fesl
