#pragma once
// Drafted by tools/gen_headers.py for Physics::RaycastReportAll: verify and
// fix; every line is from what matched files prove. sizeof 0x34 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserRaycastReport.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <stddef.h>
class NxRay;

namespace Physics {
class RaycastReportAll : public NxUserRaycastReport {
public:
  virtual bool onHit(const NxRaycastHit &hits); // slot 0, 0x00828400
  RaycastReportAll(void *a, float b, int c, int d, const NxRay *e,
                   bool f); // 0x00822070

  void *unk4;  // +0x4
  int unk8;    // +0x8
  int unkC;    // +0xC
  int unk10;   // +0x10
  float unk14; // +0x14
  float r[6];  // +0x18, NxRay (orig, dir)
  bool unk30;  // +0x30
  bool pad_0031, pad_0032,
      pad_0033; // +0x31 to the end, nothing proves a field (scalars, not
                // char[], to avoid /GS cookie)
};
} // namespace Physics
typedef char Physics__RaycastReportAll_off_unk4
    [offsetof(Physics::RaycastReportAll, unk4) == 0x4 ? 1 : -1];
typedef char Physics__RaycastReportAll_off_unk8
    [offsetof(Physics::RaycastReportAll, unk8) == 0x8 ? 1 : -1];
typedef char Physics__RaycastReportAll_off_unkC
    [offsetof(Physics::RaycastReportAll, unkC) == 0xC ? 1 : -1];
typedef char Physics__RaycastReportAll_off_unk10
    [offsetof(Physics::RaycastReportAll, unk10) == 0x10 ? 1 : -1];
typedef char Physics__RaycastReportAll_off_unk14
    [offsetof(Physics::RaycastReportAll, unk14) == 0x14 ? 1 : -1];
typedef char Physics__RaycastReportAll_off_r
    [offsetof(Physics::RaycastReportAll, r) == 0x18 ? 1 : -1];
typedef char Physics__RaycastReportAll_off_unk30
    [offsetof(Physics::RaycastReportAll, unk30) == 0x30 ? 1 : -1];
typedef char Physics__RaycastReportAll_size
    [sizeof(Physics::RaycastReportAll) == 0x34 ? 1 : -1];
