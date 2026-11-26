#include "ECResMan/ErfSource.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/TypeList.h"

extern int g_one;

template<> void std::vector<Resource>::resize(unsigned int n);
template<> Resource& ECBase::ECDynArray<Resource>::operator[](unsigned int i);

static __forceinline unsigned int GetLength(const Resource* r) { return r->length; }
static __forceinline unsigned int GetFileSize(const Resource* r) { return r->fileSize; }
static __forceinline void SetLength(Resource* r, unsigned int n) { r->length = n; }
static __forceinline void SetFileSize(Resource* r, unsigned int n) { r->fileSize = n; }

// FUNCTION: 0x004D1780
bool ECResMan::ErfSource::Add(void* param_1, unsigned int size)
{
    bool result = false;
    if (Lock(false)) {
        if (!closed) {
            ECBase::ECString* inputName = static_cast<ECBase::ECString*>(param_1);
            Resource* resource = Manager()->ReturnZero_16(inputName, &name, g_one, 0);
            if (resource != 0) {
                result = true;
                ECBase::ECString lowered = inputName->ToLowerAscii();
                void* key = &lowered;
                Resource* found = *map.Find(reinterpret_cast<ECBase::ECString*&>(key));
                if (found == 0) {
                    ECBase::ECDynArray<Resource>* vec = &resources;
                    unsigned int index = vec->InlineSize();
                    vec->resize(index + 1);
                    (*vec)[index].SetName(&lowered);
                    (*vec)[index].offset = (unsigned int)-1;
                    key = (void*)resource->length;
                    (*vec)[index].length = (unsigned int)key;
                    key = (void*)resource->fileSize;
                    (*vec)[index].fileSize = (unsigned int)key;
                    (*vec)[index].source = this;
                    key = &(*vec)[index];
                    ECBase::ECString* elemName = &(*vec)[index].name;
                    map.Add(elemName, reinterpret_cast<Resource*&>(key));
                    flag = true;
                    reinterpret_cast<TypeList*>(&list)->AddUnique(&lowered.Right(3).ToLowerAscii());
                } else {
                    ReplaceBufferIfValid(found, GetLength(resource), GetFileSize(resource), 0);
                    found->SetName(&lowered);
                    found->offset = (unsigned int)-1;
                    SetLength(found, resource->length);
                    SetFileSize(found, resource->fileSize);
                    found->source = this;
                }
                Manager()->ReleaseResource(resource);
            }
        }
        Unlock();
    }
    return result;
}
