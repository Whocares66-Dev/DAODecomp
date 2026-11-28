#include "ECResMan/ResMan.h"
#include "ECResMan/ResourceSource.h"

namespace ECResMan
{
class ErfSource
{
  public:
    bool OpenFile();
    unsigned int LoadDirectory();
};
class RIMSource
{
  public:
    void SetManagerState(int status);
    bool StartLoad(bool noPendingUser, void *continuationTask, void *continuationStatus);
    void Pump();
};
} // namespace ECResMan

// Dereferencing the lookup cursor inlines both VC8 checked-iterator tests.
typedef ECResMan::RimMap::Map RimTable;
template __forceinline RimTable::value_type &RimTable::iterator::operator*() const;
template __forceinline const RimTable::value_type &RimTable::const_iterator::operator*() const;
template <>
__declspec(noalias) ECResMan::RimMap::Cursor StringMap<ECResMan::RimEntry, ECBase::ECString>::FUN_004C5BF0(
    const ECBase::ECString &key);

// FUNCTION: 0x004C8190
bool ECResMan::ResMan::FinishRimLoad(void *source, int a, int b)
{
    volatile bool ok = false;
    ResourceSource *src = (ResourceSource *)source;
    if (src->Lock(false))
    {
        if (!((ErfSource *)source)->OpenFile())
            return false;
        {
            if (((ErfSource *)source)->LoadDirectory() > 0)
            {
                ((RIMSource *)source)->SetManagerState(1);
                if (((RIMSource *)source)->StartLoad(false, (void *)a, (void *)b))
                {
                    ((RIMSource *)source)->Pump();
                    ok = true;
                }
            }
            src->Unlock();
            if (*(bool *)&ok)
            {
                int priority = src->priority;
                ResourceSource *local = src;
                ECBase::ECString *name = &src->name;
                AddSource(name, src->GetSortRank(), reinterpret_cast<void *>(priority), 0, &local, 0, 0);
                ECBase::ECString lower;
                src->GetFileName().ToLowerAscii(lower);
                rimMutex.Lock(-1);
                RimMap::Cursor result = rimMap.FUN_004C5BF0(lower);
                if (result.second == true)
                    (*result.first).second.loaded = true;
                rimMutex.Unlock();
            }
        }
    }
    return ok;
}
