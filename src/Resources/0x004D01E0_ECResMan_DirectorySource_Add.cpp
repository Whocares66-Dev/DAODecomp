#include "ECResMan/DirectorySource.h"
#include "ECResMan/TypeList.h"
#include "ECFileAccess/FileAccess.h"

extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

namespace ECResMan {
bool __cdecl IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot);
}

inline __declspec(noinline) bool ECResMan::ResourceMap::Add(ECBase::ECString* const& key, Resource* const& val)
{
    return insert(value_type(key, val)).second;
}

// FUNCTION: 0x004D01E0
bool ECResMan::DirectorySource::Add(void* name, unsigned int size)
{
    ECBase::ECString* resName = (ECBase::ECString*)name;
    if (!IsValidResourceName(*resName, false)) {
        return false;
    }
    unsigned int fileSize = size;
    bool result = false;
    if (!closed && open) {
        if (fileSize == 0) {
            ECFileAccess::FileAccess file(folder + *resName, DAT_00AF0444, DAT_00AF0458, 2);
            if (file.handle != (void*)-1) {
                fileSize = file.Size();
            }
        }
        Resource* existing = (Resource*)Find(resName);
        if (existing != 0) {
            ReplaceBufferIfValid(existing, fileSize, fileSize, 0);
            result = true;
        } else {
            Resource* newRes = new Resource();
            if (newRes != 0) {
                newRes->SetName(resName);
                newRes->offset = 0;
                newRes->fileSize = fileSize;
                newRes->length = fileSize;
                newRes->source = this;
                map.Add(&newRes->name, newRes);
                result = true;
                ((TypeList*)&list)->AddUnique(&resName->Right(3).ToLowerAscii());
            }
        }
    }
    return result;
}
