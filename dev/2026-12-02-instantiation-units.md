# Explicit-instantiation units (2026-12-02)

To make the final link define the STL members our code calls, these units hold annotated explicit
instantiations (each MATCHes the exe). They are not original translation units: the callers' headers declare the
members with body-less `template<>` specialisations (added while decompiling to keep the calls out of line), which
stops the compiler instantiating them where the original object did. Fold each back into its original unit once
those declarations are replaced by the source shape that gives the same calls.

- src/App/OptionStringArrays.cpp
- src/Core/PoolStringFind.cpp
- src/Core/ThreadManagerContainers.cpp
- src/Data/TokenPathVector.cpp
- src/GUI/GFxValueVector.cpp
- src/Messaging/WideStreamInstances.cpp
- src/Online/OfferVectors.cpp
- src/Online/UnsignedDeque.cpp
- src/Physics/CollisionOutputVector.cpp
- src/Rendering/ClothVectors.cpp
- src/Rendering/DeviceStatePairVector.cpp
- src/Rendering/LightReferenceVector.cpp
- src/Rendering/ObjectVectors.cpp
- src/Rendering/ShaderParameterVector.cpp
- src/Rendering/StringStreamInstances.cpp
- src/Rendering/WStringVector.cpp
- src/Resources/DirectoryEntryList.cpp
- src/Resources/ECStringList.cpp
- src/Resources/GffTemplateVector.cpp
- src/Resources/ResourceArrayVector.cpp
