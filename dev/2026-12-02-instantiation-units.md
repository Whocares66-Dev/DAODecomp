# Explicit-instantiation units (2026-12-02)

To make the final link define the STL members our code calls, these units hold annotated explicit
instantiations (each MATCHes the exe). They are not original translation units: the callers' headers declare the
members with body-less `template<>` specialisations (added while decompiling to keep the calls out of line), which
stops the compiler instantiating them where the original object did. Fold each back into its original unit once
those declarations are replaced by the source shape that gives the same calls.

Folded back 2026-12-02 (docs/compiler_tips.md, "Template members called out of line"): with the callers' body-less declarations deleted, or written as `template __declspec(noinline)` instantiations in the calling unit, the callers' objects define these members with the exe's bytes; each annotation moved to the calling unit by name and 17 units were deleted. These units remain:

- src/Core/PoolStringFind.cpp
- src/Rendering/ClothVectors.cpp
- src/Rendering/WStringVector.cpp
- src/Scripting/EffectMatcherVectorStl.cpp
- src/World/MapNoteList.cpp

Their callers define no object of the member yet (declarations in ECBase/ECString.h with 1,411 includers, not tried; ClothDescription.h and MaterialStateBuilderXML2.h still needed by the calling unit; the two last are member bodies no header holds). src/Core/ContainerLinkDefsD.cpp holds engine template bodies (WStringMap, DefaultSet) that belong in their headers out of class; not done.
