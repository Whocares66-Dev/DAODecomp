#include "ECResMan/ErfSource.h"
#include "ECResMan/ReadRequestTask.h"
#include "Multithreading/ThreadManager.h"
#include "MD5.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include <string.h>
#include "ECResMan/ResMan.h"
#include "ECResMan/TypeList.h"

extern int g_one;
extern unsigned char DAT_00AF0460;
template<> void ECBase::ECDynArray<Resource>::Clear(bool);
template<> ECResMan::ResourceMap::Cursor ECBase::ECHashMap<ECBase::ECString*, Resource*>::erase(ECResMan::ResourceMap::Cursor*);
template<> bool std::vector<Resource>::empty() const;
template<> ECBase::ECDynArray<Resource>::ECDynArray(unsigned int);

template<> void std::vector<Resource>::resize(unsigned int n);
template<> Resource& ECBase::ECDynArray<Resource>::operator[](unsigned int i);

static __forceinline unsigned int GetLength(const Resource* r) { return r->length; }
static __forceinline unsigned int GetFileSize(const Resource* r) { return r->fileSize; }
static __forceinline void SetLength(Resource* r, unsigned int n) { r->length = n; }
static __forceinline void SetFileSize(Resource* r, unsigned int n) { r->fileSize = n; }

// FUNCTION: 0x004CE190
ECResMan::ErfSource::ErfSource()
    : ResourceSource(L"", 0, false),
      unk8C(0), unk90(0), id(0), unkA8(0), key0(0), key1(0), resources(0)
{
}



// FUNCTION: 0x004D0930
bool ECResMan::ErfSource::RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate)
{
    bool result = false;
    if (Lock(false)) {
        if (resource != 0 && !closed && open && file != 0) {
            ReadRequestTask* waiter = (ReadRequestTask*)ReadRequestTask::CreateForFile(file, a, 1, b);
            void* task = resource->GetReadRequest();
            if (immediate) {
                waiter->unk8 = (Multithreading::Task*)task;
                waiter->Execute(0.0f);
            } else {
                ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::Task*)waiter, (Multithreading::Task*)task);
            }
            result = true;
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004D09D0
bool ECResMan::ErfSource::SetKeyFromPassword(void* password)
{
    MD5 md5;
    char local[16];
    memset(local, 0, 16);
    if (((int*)password)[5] != 0) {
        md5.HashString((WString*)password, (unsigned char*)local);
    }
    bool result = true;
    int i = 0;
    do {
        unsigned char c = ((unsigned char*)local)[i];
        if (c != keyCheck[i])
            goto fail;
        i = i + 1;
    } while (i < 16);
    if (unkA8 != 0) {
        unsigned long long v = ((ECBase::ECString*)password)->ToInt64();
        key0 = (int)v;
        key1 = (int)(v >> 32);
        if (v != 0) {
            result = true;
        } else {
fail:
            result = false;
        }
    }
    return result;
}

// FUNCTION: 0x004D0D70
bool ECResMan::ErfSource::Empty(bool a, bool b) {
    bool all = true;
    if (!Lock(true))
        return true;
    if (closed && open) {

        ResourceMap::Cursor old;
        ResourceMap::Cursor it = map.First();
        if (it.second) {
            do {
                Resource* resource = map.GetValue(it);
                old.first = it.first;
                old.second = it.second;
                map.Next(it);
                if (resource && (resource->referenceCount <= 0 || resource->UpdateLoadState() == 1)) {
                    map.erase(&old);
                    resource->ReplaceBuffer(0, 0, 0);
                } else if (!resource) {
                    map.erase(&old);
                } else {
                    all = false;
                }
            } while (it.second);
            if (!all)
                goto unlock;
        }
        resources.Clear(false);
    }
unlock:
    Unlock();
    return true;
}

// FUNCTION: 0x004D0EC0
void ECResMan::ErfSource::Close() {
    closed = true;
    bool all = true;

    ResourceMap::Cursor it;
    ResourceMap::Cursor old;
    map.Last(&it);
    if (it.second) {
        do {
            Resource* resource = map.GetValue(it);
            if (resource) {
                int canDelete = 1;
                if (resource->referenceCount > 0) canDelete = resource->UpdateLoadState();
                if (canDelete == 1) {
                    old.first = it.first;
                    old.second = it.second;
                    map.Previous(&it);
                    map.erase(&old);
                    resource->ReplaceBuffer(0, 0, 0);
                } else {
                    map.Previous(&it);
                    all = false;
                }
            }
        } while (it.second);
        if (!all) return;
    }
    resources.Clear(false);
}

// FUNCTION: 0x004D16B0
bool ECResMan::ErfSource::LoadDirectory()
{
    bool result = false;
    if (resources.empty()) {
        unsigned int count = 0;
        unsigned int unused = 0;
        unsigned int flags = 0;
        ResMan* mgr = Manager();
        if (mgr->Lock(0)) {
            if (file != 0) {
                if (file->Seek(DAT_00AF0460, 0, 0) == 0) {
                    if (ReadHeader(&count, &unused, (unsigned short*)&flags) == 1) {
                        result = ReadDirectory(count, 0);
                    }
                }
            }
            mgr->UnindexSourceByType(this);
            mgr->IndexSourceByType(this);
            mgr->NotifySourceListeners(0, this);
            mgr->Unlock();
        }
    }
    return result;
}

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

// FUNCTION: 0x004D19D0
ECResMan::ErfSource::ErfSource(void* name, unsigned int arg2, unsigned int arg3)
    : ResourceSource(*(const ECBase::ECString*)name, arg2, (unsigned char)arg3),
      unk8C(0), unk90(0), id(0), unkA8(0), key0(0), key1(0), resources(0)
{
    if (OpenFile() == 1) {
        arg3 = 0;
        arg2 = 0;
        name = 0;
        if (ReadHeader(&arg3, &arg2, (unsigned short*)&name) == 1 && arg2 == 0) {
            if (unk90 != 0) {
                if (EclipseGame::Get() != 0) {
                    if (EclipseGame::Get()->GetOnlineFeatures()->UnlockErfSource(this)) {
                        if (ReadDirectory(arg3, 0) == 1)
                            open = true;
                    } else {
                        open = true;
                    }
                }
            } else {
                if (ReadDirectory(arg3, 0) == 1)
                    open = true;
            }
        }
        if (open)
            return;
    }
    if (file != 0) {
        delete file;
        file = 0;
    }
}

// FUNCTION: 0x004D1B00
void* __stdcall ECResMan::ErfSource::Create(void* a, void* b, void* c, void* d, void* e)
{
    return new ECResMan::ErfSource(a, (unsigned int)b, (unsigned int)e);
}









