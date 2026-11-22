#pragma once

// ctype_base is used only as a facet base; the executable has no standalone table.
namespace std { struct __declspec(novtable) ctype_base; }

// VC8 owns the verified ios_base / _Iosb<int> hierarchy and basic_ios layout.
#include <ios>
