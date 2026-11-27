// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041E4B0.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include <windows.h>
#include <stdio.h>

namespace DirtySDK {
void __cdecl TelemApiUpdate(TelemApiRef *telemetry); // 0x00445900
}

extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;
const char *FUN_0041E700();

#pragma pack(push, 1)
struct TelemetryValueText {
  char first;
  int words[3];
  short tail;
  char last;
};
#pragma pack(pop)

namespace Fesl {

// Updates the telemetry client from the idle-listener subobject.
// FUNCTION: 0x0041E520
void FeslUnknown_0041E4B0::vf04(int) { DirtySDK::TelemApiUpdate(telemetry); }

// FUNCTION: 0x0041E530
void FeslUnknown_0041E4B0::FUN_0041E530(char enabled) {
  if (state == 2)
    DirtySDK::TelemApiControl(telemetry, 0x68616c74, enabled == 0, 0);
}

// FUNCTION: 0x0041E560
int FeslUnknown_0041E4B0::FUN_0041E560(int type, int value, const char *text) {
  if (DirtySDK::TelemApiStatus(telemetry, 0x68616c74, 0, 0) == 0) {
    DirtySDK::TelemApiEvent(telemetry, type, value, text);
    return 0;
  }
  return -0x44d;
}

// Formats an integer for the telemetry event.
// FUNCTION: 0x0041E5B0
__declspec(noinline) int FeslUnknown_0041E4B0::FUN_0041E5B0(int type, int key,
                                                            int value) {
  TelemetryValueText buffer = {0};
  char *text = reinterpret_cast<char *>(&buffer);
  sprintf(text, "%d", value);
  return FUN_0041E560(type, key, text);
}

// Formats a floating-point value for the telemetry event.
// FUNCTION: 0x0041E610
__declspec(noinline) void FeslUnknown_0041E4B0::FUN_0041E610(int type, int key,
                                                             float value) {
  TelemetryValueText buffer = {0};
  char *text = reinterpret_cast<char *>(&buffer);
  sprintf(text, "%f", value);
  FUN_0041E560(type, key, text);
}

// Enables event transmission and updates the telemetry interface state.
// FUNCTION: 0x0041E670
void FeslUnknown_0041E4B0::vf04() {
  DirtySDK::TelemApiControl(telemetry, 0x68616c74, 0, 0);
  unk10 = 2;
}

} // namespace Fesl

// FUNCTION: 0x0041E7B0
int FUN_0041E7B0(int type, int key, const char *text) {
  Fesl::FeslUnknown_0041E4B0 *telemetry =
      static_cast<Fesl::FeslUnknown_0041E4B0 *>(DAT_00C1D9E4->managers[7]);
  if (telemetry)
    return telemetry->FUN_0041E560(type, key, text);
  return -1;
}

// FUNCTION: 0x0041E7E0
int FUN_0041E7E0(int type, int key, int value) {
  Fesl::FeslUnknown_0041E4B0 *telemetry =
      static_cast<Fesl::FeslUnknown_0041E4B0 *>(DAT_00C1D9E4->managers[7]);
  if (telemetry)
    return telemetry->FUN_0041E5B0(type, key, value);
  return -1;
}

// Reports the operating system and available disk space.
// FUNCTION: 0x00423840
void Fesl::FeslUnknown_0041E4B0::FUN_00423840() {
  FUN_0041E560(0x48445752, 0x4f505359, FUN_0041E700());
  float space = 0.0f;
  LARGE_INTEGER available;
  if (GetDiskFreeSpaceExA(0, reinterpret_cast<PULARGE_INTEGER>(&available), 0,
                          0))
    space = static_cast<float>(available.QuadPart * 9.313225746154785e-10);
  FUN_0041E610(0x48445752, 0x48445350, space);
}
