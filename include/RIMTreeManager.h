#pragma once
#include "RimUnloadedMessage.h"
#include "Messages/IObservable.h"
namespace Gff4 { class StructReader; }
#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
class RIMTree;
class RIMTreeManager;
namespace Core { struct Vector { template<class T> bool VectorContains(T*); template<class T> void VectorRemoveValue(T*); template<class T> void VectorRemoveValue(T); template<class T> int VectorIndexOf(T*); }; }
namespace Messages {
class Observable : public IObservable { public: Observable() { observers=0; } virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); int observers; };
}
class RIMTree { public: ECBase::ECString name; char pad1C[0x3c]; RIMTree* parent; char pad5C[0x20]; RIMTree(RIMTreeManager*); ~RIMTree(); RIMTree* FindNode(void*); bool UpdateUnload(); bool Load(); bool AreAllRimsLoaded(); ECBase::ECDynArray<ECBase::ECString>* GetAddress_0x48(); static ECBase::ECString __cdecl MakeRimFileName(const ECBase::ECString&); void CollectDescendants(ECBase::ECDynArray<RIMTree*>*); void ReadFromStruct(Gff4::StructReader*, RIMTree*, const ECBase::ECString*); };
class RIMTreeManager : public Messages::Observable { public:
 RIMTreeManager(); virtual ~RIMTreeManager(); void Clear(); void SendRimLoaded(void*); void SendRimUnloaded(const ECBase::ECString&); bool IsLoaded(unsigned); bool IsLoading(unsigned); RIMTree* FindNode(void*); bool Update(float); bool Unload(RIMTree*); void RequestLoad(RIMTree*); bool ReadTree(Gff4::StructReader*,const ECBase::ECString*);
 __forceinline void RegisterTree(RIMTree* tree, const ECBase::ECString* parentName) { if (!parentName) rootTree=tree; else childTrees.push_back(tree); }
 RIMTree* rootTree; ECBase::ECDynArray<RIMTree*> loadedTrees, loadingTrees, queuedTrees, unloadingTrees; float unloadTimer; ECBase::ECDynArray<RIMTree*> childTrees;
};
