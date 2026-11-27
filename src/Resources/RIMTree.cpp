#include "RIMTreeManager.h" // verified class header (tools/adopt.py)
#include "ECResMan/ResMan.h"
#include "WStringMap.h"

namespace
{
struct RimTreeMethods : RIMTree {
    ECBase::ECString GetRimPath(const ECBase::ECString&);
    bool HasNoChildren() const;
    void AppendChildren(ECBase::ECDynArray<RIMTree*>*);
};
struct VectorAccess {
    template <class T> T* VectorAtOrEmpty(unsigned);
};
}

// From src/Resources/0x00A58510_RIMTree_MakeRimFileName.cpp
// FUNCTION: 0x00A58510
ECBase::ECString RIMTree::MakeRimFileName(const ECBase::ECString& name)
{
    ECBase::ECString result(name);
    if (!result.empty()) {
        result.append(L".rim");
    }
    return result;
}

// From src/Resources/0x00A587E0_RIMTree_AreAllRimsLoaded.cpp
// FUNCTION: 0x00A587E0
bool RIMTree::AreAllRimsLoaded()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString>* names
        = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(reinterpret_cast<char*>(this) + 0x48);
    unsigned count = names->size();
    for (unsigned i = 0; i < count; ++i) {
        ECBase::ECString out = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
        if (ECResMan::Manager()->GetRimLoadState(&out) != 2) {
            result = false;
            break;
        }
    }
    return result;
}

// From src/Resources/0x00A588F0_RIMTree_Load.cpp
// FUNCTION: 0x00A588F0
bool RIMTree::Load()
{
    ECBase::ECDynArray<ECBase::ECString>* names
        = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(reinterpret_cast<char*>(this) + 0x48);
    bool result = true;
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ECBase::ECString name
                = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
            int st = ECResMan::Manager()->GetRimLoadState(&name);
            if (st != 2 && st != 1) {
                ECBase::ECString path = static_cast<RimTreeMethods*>(this)->GetRimPath(
                    (*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
                ECResMan::Manager()->AddSource(&path, true, 0x186a7, 0, 0, 0, 0);
                result = ECResMan::Manager()->LoadRim(&name, false, 0, 0, -1, -1, -1);
                if (!result)
                    break;
                (*reinterpret_cast<RIMTreeManager**>(pad5C))
                    ->SendRimLoaded(const_cast<ECBase::ECString*>(
                        &(*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]));
            }
        } while (++i < count);
    }
    return result;
}

// From src/Resources/0x00A58B00_RIMTree_UpdateUnload.cpp
// FUNCTION: 0x00A58B00
bool RIMTree::UpdateUnload()
{
    bool result = true;
    ECBase::ECDynArray<ECBase::ECString>* names
        = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(reinterpret_cast<char*>(this) + 0x48);
    unsigned count = names->size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ECBase::ECString name
                = MakeRimFileName((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
            if (ECResMan::Manager()->IsRimRegistered(&name) == true) {
                int state = ECResMan::Manager()->GetRimLoadState(&name);
                if (state == 2 || state == 1) {
                    (*reinterpret_cast<RIMTreeManager**>(pad5C))
                        ->SendRimUnloaded((*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
                    ECResMan::Manager()->ReleaseRim(&name);
                    result = false;
                } else if (state == 3)
                    result = false;
                else if (state == 0) {
                    ECBase::ECString path = static_cast<RimTreeMethods*>(this)->GetRimPath(
                        *reinterpret_cast<VectorAccess*>(names)->VectorAtOrEmpty<ECBase::ECString>(i));
                    ECResMan::Manager()->ReleaseSource(&path);
                }
            } else {
                ECBase::ECString path = static_cast<RimTreeMethods*>(this)->GetRimPath(
                    (*static_cast<const ECBase::ECDynArray<ECBase::ECString>*>(names))[i]);
                ECResMan::Manager()->ReleaseSource(&path);
            }
        } while (++i < count);
    }
    return result;
}

__declspec(noinline) bool RimTreeMethods::HasNoChildren() const
{
    unsigned n = *reinterpret_cast<const volatile unsigned*>(pad1C + 8);
    return n == 0;
}

// From src/Resources/0x00A58E30_RIMTree_FindNode.cpp
// FUNCTION: 0x00A58E30
RIMTree* RIMTree::FindNode(void* key)
{
    RIMTree* self = this;
    if (name.EqualsNoCase(static_cast<ECBase::ECString*>(key)) == true
        && static_cast<RimTreeMethods*>(this)->HasNoChildren() == true)
        return this;
    WStringMap<RIMTree*>& childMap = *reinterpret_cast<WStringMap<RIMTree*>*>(pad1C);
    RIMTree* c = childMap.GetOrDefault(*static_cast<const ECBase::ECString*>(key));
    if (c != 0 && static_cast<RimTreeMethods*>(c)->HasNoChildren() == true)
        return c;
    struct Scan {
        WStringMap<RIMTree*>::Map::const_iterator it;
        unsigned char valid;
    } scan;
    if (childMap.map.size() != 0) {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid) {
            RIMTree** value = scan.valid
                ? const_cast<RIMTree**>(&scan.it->second)
                : &reinterpret_cast<WStringMap<RIMTree*>*>(self->pad1C)->defaultValue;
            RIMTree* child = *value;
            void* k = key;
            RIMTree* r = child->FindNode(k);
            if (r)
                return r;
            if (!scan.valid)
                return 0;
            ++scan.it;
            if (scan.it == childMap.map.end())
                break;
        }
    }
    return 0;
}

template<> unsigned int std::vector<RIMTree*>::size() const;

// From src/Resources/0x00A595B0_RIMTree_CollectDescendants.cpp
// FUNCTION: 0x00A595B0
void RIMTree::CollectDescendants(ECBase::ECDynArray<RIMTree*>* outVector)
{
    RIMTree* local = this;
    outVector->push_back(local);
    static_cast<RimTreeMethods*>(this)->AppendChildren(outVector);
    unsigned int i = 0;
    if (outVector->size() > 0) {
        do {
            RIMTree** first = outVector->RawFirst();
            unsigned int n = first ? (unsigned int)(outVector->RawLast() - first) : 0;
            RIMTree** p;
            if (i < n) {
                _ReadWriteBarrier();
                p = first + i;
            } else {
                p = &ECBase::ECDynArray<RIMTree*>::s_default;
            }
            static_cast<RimTreeMethods*>(*p)->AppendChildren(outVector);
            i = i + 1;
        } while (i < outVector->size());
    }
}
