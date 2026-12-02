#pragma once

// Out-of-line `return 0x7FFFFFFF` helper (0x00413770, __cdecl); the task and
// object-construction callers pass it as their upper bound.
int __cdecl GetMaxInt();
