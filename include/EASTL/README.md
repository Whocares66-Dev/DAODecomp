# EASTL headers for FESL

The VC8 include subset uses [EASTL b76917f2a8e6](https://github.com/paulhodge/EASTL/commit/b76917f2a8e6)
for the vector, list, string, and fixed-map implementations. The vector-map
header and EABase headers are from
[EASTL ef2dac0531b3](https://github.com/electronicarts/EASTL/commit/ef2dac0531b3cb2cc2a1ff68e5507adfb2579fbf).
The older EASTL headers retain their notices, and the later revision's
license accompanies this subset.

The project configuration uses FESL's out-of-line allocator. On compilers
without initializer lists, the vector-map initializer-list overloads are
disabled.
