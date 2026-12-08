#pragma once
#include "RimUnloadedMessage.h"
#include "Messages/Observable.h"
namespace Gff4
{
class StructReader;
}
#include "dao_vc8_intrin.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
class RIMTreeManager;
#include "Core/Vector.h"
class RIMTree
{
  public:
    RIMTree(RIMTreeManager *manager);                                              // 0x00A59490
    ~RIMTree();                                                                    // 0x00A59520
    ECBase::ECDynArray<ECBase::ECString> *GetAddress_0x48();                       // 0x00A58300
    static ECBase::ECString __cdecl MakeRimFileName(const ECBase::ECString &name); // 0x00A58510
    ECBase::ECString GetRimPath(const ECBase::ECString &name);                     // 0x00A58590
    bool AreAllRimsLoaded();                                                       // 0x00A587E0
    bool Load();                                                                   // 0x00A588F0
    bool UpdateUnload();                                                           // 0x00A58B00
    bool HasNoChildren() const;                                                    // 0x00A58D40
    RIMTree *FindNode(ECBase::ECString *key);                                                  // 0x00A58E30
    void AppendChildren(ECBase::ECDynArray<RIMTree *> *outVector);                 // 0x00A58FC0
    void CollectDescendants(ECBase::ECDynArray<RIMTree *> *outVector);             // 0x00A595B0
    void ReadFromStruct(Gff4::StructReader *, RIMTree *,
                        const ECBase::ECString *); // 0x00A59980

    ECBase::ECString name;                         // +0x00
    WStringMap<RIMTree *> children;                // +0x1C
    ECBase::ECDynArray<ECBase::ECString> rimNames; // +0x48
    RIMTree *parent;                               // +0x58
    RIMTreeManager *manager;                       // +0x5C
    ECBase::ECString addinFolder;                  // +0x60
};
class RIMTreeManager : public Messages::Observable
{
  public:
    RIMTreeManager();
    virtual ~RIMTreeManager();
    void Clear();
    void SendRimLoaded(const ECBase::ECString *);
    void SendRimUnloaded(const ECBase::ECString &);
    bool IsLoaded(RIMTree *);
    bool IsLoading(RIMTree *);
    RIMTree *FindNode(ECBase::ECString *);
    bool Update(float);
    bool Unload(RIMTree *);
    void RequestLoad(RIMTree *);
    bool ReadTree(Gff4::StructReader *, const ECBase::ECString *);
    __forceinline void RegisterTree(RIMTree *tree, const ECBase::ECString *parentName)
    {
        if (!parentName)
            rootTree = tree;
        else
            childTrees.push_back(tree);
    }
    RIMTree *rootTree;
    ECBase::ECDynArray<RIMTree *> loadedTrees, loadingTrees, queuedTrees, unloadingTrees;
    float unloadTimer;
    ECBase::ECDynArray<RIMTree *> childTrees;
};
