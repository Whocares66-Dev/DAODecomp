#include <windows.h>
#include "GdaStore.h"
#include "ECBase/ECString.h"
#include "ECResMan/NameList.h"
#include "ECResMan/ResMan.h"
#include "G2DA.h"
#include "M2DA.h"

// The standard-library members ResourceSource.cpp and GdaStore.cpp calls out of line (declared there without a body).

typedef std::list<ECBase::ECString> StringList;

// FUNCTION: 0x004C68E0 std::list<ECBase::ECString>::push_back
template __declspec(noinline) void StringList::push_back(const ECBase::ECString &);

// FUNCTION: 0x004E0820 std::list<ECBase::ECString>::sort
template __declspec(noinline) void StringList::sort();
