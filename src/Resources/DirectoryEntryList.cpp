#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory

// The standard-library members ECFileAccess.cpp and SaveGame.cpp calls out of line (declared there without a body).

typedef std::list<ECFileAccess::DirectoryEntry> EntryList;

// FUNCTION: 0x004C93E0 std::list<ECFileAccess::DirectoryEntry>::push_back
template __declspec(noinline) void EntryList::push_back(const ECFileAccess::DirectoryEntry &);

// FUNCTION: 0x004C9550 std::list<ECFileAccess::DirectoryEntry>::sort
template __declspec(noinline) void EntryList::sort();

