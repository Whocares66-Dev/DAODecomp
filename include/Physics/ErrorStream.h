#pragma once
// Drafted by tools/gen_headers.py for Physics::ErrorStream: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Physics {
class ErrorStream {
public:
    // virtual void __stdcall reportError(int code, char* param_2, char* param_3, long param_4);  // override slot 0, 0x00818870 (not declared: base has no header)
    // virtual int __stdcall reportAssertViolation(char* param_1, char* param_2, int line);  // override slot 1, 0x00818AE0 (not declared: base has no header)
    // virtual void vf08();  // override slot 2, 0x00455850 (not declared: base has no header)

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
}
typedef char Physics__ErrorStream_size[sizeof(Physics::ErrorStream) == 0x1 ? 1 : -1];
