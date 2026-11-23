#pragma once
#include "GRefCountBaseImpl.h"

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

// GImage installs the intermediate vftable before constructing GImageBase.
class GImage;
template<> class GRefCountBase<GImage> : public GRefCountBaseImpl {};
