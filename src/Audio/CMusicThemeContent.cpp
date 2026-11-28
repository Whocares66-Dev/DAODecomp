#include "EclipsePrivate/CMusicThemeContent.h"
#include <memory>

// From
// src/Audio/0x005BE190_EclipsePrivate_CMusicThemeContent_CMusicThemeContent.cpp
// Instantiating construction emits the vftable and its inline destructor in
// this object.
// FUNCTION: 0x005BE190 EclipsePrivate::CMusicThemeContent::~CMusicThemeContent
template void std::allocator<EclipsePrivate::CMusicThemeContent>::construct(EclipsePrivate::CMusicThemeContent *,
                                                                            const EclipsePrivate::CMusicThemeContent &);
