#pragma once
// SmartData::TokenManager, the smart-data tree's root registry, from the exe:
// - 0xA8 bytes (TokenManager::Get 0x00455BF0 pushes 0xA8 before operator new,
// then the constructor 0x005C7470);
// - vftable 0x00AFFD44, one slot: GetName 0x005C7440 (`mov eax, offset s_name;
// ret`);
// - +0x04 the named member table, an Attribute<ECHashMap<unsigned,
// IAttribute*>, NamedMemberLookup> (its constructor
//   0x005C5C20 at 0x005C74CE; ends at +0x40);
// - +0x40 the lookups, an ECDynArray (constructor 0x0040D610 at 0x005C7504; the
// constructor pushes this+4 into it,
//   0x005C7526);
// - +0x50 the placeholder SmartObject (0x005C5CA0 at 0x005C7511;
// SetPlaceholderObject 0x005C6750 reads it). RegisterToken (0x00456540 out of
// line, ret 8): hash the name, SetObject, then name the key in the member table
// (slot 0x14, SetMemberName). Inline here: GUI::ScaleformManager's constructor
// 0x00517790 has the same body in place.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenPath.h"
#include "NoWinClassMacros.h"
#include <vector>

namespace SmartData
{

class TokenManager
{
  public:
    TokenManager();
    virtual const ECBase::ECString *GetName();
    static TokenManager *Get();
    void UpdateAll(float dt); // 0x005C6430 (never reads this)
    // 0x005C6650, ret 8
    void SetObject(unsigned int hash, SmartObject *object);
    void RegisterToken(const ECBase::ECString &name, SmartObject *object)
    {
        unsigned int hash = Crc32Wide(name.c_str(), name.size());
        SetObject(hash, object);
        tokens.SetMemberName(&name, hash);
    }
    void ClearObject(unsigned int hash); // 0x005C6710
    // the member table's slots on the roots: 0x005C5F70 AddMember and 0x005C5F80
    // RemoveMember called directly on the member, 0x005C5F90 FindMember through
    // IAttribute's slot-0 vcall thunk 0x006796E0
    void SetRoot(unsigned int key, IAttribute *attribute);
    void RemoveRoot(unsigned int key);
    IAttribute *FindRoot(unsigned int key);
    SmartObject *GetObject(unsigned int key);             // 0x005C6230: FindRoot(key), then its Get
    SmartObject *GetObjectByName(ECBase::ECString *name); // 0x00650F70: tokens.GetMemberId(key), then GetObject
    unsigned int FindKeyOfObject(SmartObject *object);    // 0x005C6550: 0xFFFFFFFF when absent
                                                          // (~SmartObject 0x005C5B30)
    void SetPlaceholderObject(unsigned int key);          // 0x005C6750: SetObject(key, &placeholder)
    // 0x005C6F20: the member names of every lookup (push_back 0x0040AB40,
    // std::vector<ECBase::ECString>)
    void ListRootMemberNames(ECBase::ECDynArray<ECBase::ECString> &names);
    static ECBase::ECString s_name;
    static ECBase::ECString s_openBracket;
    static ECBase::ECString s_closeBracket;
    // 0x005C6E80 (Find, ret 8): ResolvePath(TokenPath(path, '.'), trail)
    IAttribute *Find(const ECBase::ECString &path, std::vector<IAttribute *> *trail);
    IAttribute *ResolvePath(const TokenPath &path, std::vector<IAttribute *> *trail);
    IAttribute *Resolve(const TokenPath &path, std::vector<IAttribute *> *trail); // 0x005C6F10
    ECBase::ECString GetTokenText(const TokenPath &tokenPath);                    // 0x005C7000
    // 0x005C7050: replaces each bracketed token path of text by its value; the
    // paths found go to outTokenPaths
    ECBase::ECString ReplaceTokens(const ECBase::ECString &text, std::vector<TokenPath> *outTokenPaths);

    typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                      NamedMemberLookup, InternalStorage, ObserverNotification>
        TokenMap;
    TokenMap tokens;                        // +0x04
    ECBase::ECDynArray<TokenMap *> lookups; // +0x40
    SmartObject placeholder;                // +0x50
};

} // namespace SmartData

// Clears the object of a named token (the name is the caller's temporary); the
// game modes and screens expand it in their destructors and shutdowns.
inline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(&name));
}

// ClearTokenObject through the token table's IAttribute interface (a virtual
// GetMemberId call).
inline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    SmartData::IAttribute *tokens = &manager->tokens;
    manager->ClearObject(tokens->GetMemberId(&name));
}

// Removes the root registered under a token name.
inline void RemoveTokenRoot(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->RemoveRoot(manager->tokens.GetMemberId(&name));
}

// The object registered under a token name.
inline SmartData::SmartObject *GetTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return manager->GetObject(manager->tokens.GetMemberId(&name));
}
