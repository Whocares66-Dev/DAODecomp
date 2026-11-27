#pragma once
// Physics::ErrorStream: the NxUserOutputStream the game hands to PhysX
// (reportError, reportAssertViolation, print; the SDK's destructor is slot 3).
// Size 0x4: the vftable pointer only. Slot targets: 0x00818870 reportError,
// 0x00818AE0 reportAssertViolation, 0x00455850 print (a no-op), 0x00818850 the
// scalar deleting destructor.
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserOutputStream.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <stddef.h>

namespace Physics {
class ErrorStream : public NxUserOutputStream {
public:
  virtual ~ErrorStream() {} // inline: ~PhysicsManager inlines it (its scalar
                            // deleting destructor is listed above)
  virtual void reportError(NxErrorCode code, const char *message,
                           const char *file, int line); // 0x00818870
  virtual NxAssertResponse reportAssertViolation(const char *message,
                                                 const char *file,
                                                 int line); // 0x00818AE0
  virtual void print(const char *message);                  // 0x00455850
};
} // namespace Physics
typedef char
    Physics__ErrorStream_size[sizeof(Physics::ErrorStream) == 0x4 ? 1 : -1];
