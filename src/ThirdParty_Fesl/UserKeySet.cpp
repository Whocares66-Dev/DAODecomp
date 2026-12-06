// The 7 forward-calling COMDATs at 0x00442230..0x004424AF precede the Fesl user
// manager object (0x004424B0..0x00443FC0): UserKey's scalar deleting destructor
// and the eastl::set<UserKey> / eastl::set<UserInfo *> methods call UserKey::~UserKey
// (0x004424E0) and UserKey::operator< (0x004424F0) out of line because UserKey's
// out-of-line bodies live in UserManagerImpl.cpp.

// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004422B0.h"

typedef Fesl::UserKeySet::base_type UserKeyTree;
typedef Fesl::TempIdSet::base_type UserInfoTree;

// FUNCTION: 0x00442230 Fesl::UserKey::`scalar deleting destructor'
// FUNCTION: 0x00442250 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::find
template UserKeyTree::iterator UserKeyTree::find(const Fesl::UserKey &);
// FUNCTION: 0x004422B0 eastl::rbtree<Fesl::UserInfo *,Fesl::UserInfo *,eastl::less<Fesl::UserInfo *>,eastl::allocator,eastl::use_self<Fesl::UserInfo *>,0,1>::DoNukeSubtree
template void UserInfoTree::DoNukeSubtree(UserInfoTree::node_type *);
// FUNCTION: 0x004422F0 eastl::rbtree<Fesl::UserInfo *,Fesl::UserInfo *,eastl::less<Fesl::UserInfo *>,eastl::allocator,eastl::use_self<Fesl::UserInfo *>,0,1>::rbtree
template eastl::set<Fesl::UserInfo *>::set(const eastl::allocator &);
// FUNCTION: 0x00442330 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::DoNukeSubtree
template void UserKeyTree::DoNukeSubtree(UserKeyTree::node_type *);
// FUNCTION: 0x00442370 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::DoInsertValueImpl
template UserKeyTree::iterator UserKeyTree::DoInsertValueImpl(UserKeyTree::node_type *, const Fesl::UserKey &, bool);
// FUNCTION: 0x00442400 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::DoInsertValue
template eastl::pair<UserKeyTree::iterator, bool> UserKeyTree::DoInsertValue(const Fesl::UserKey &, eastl::true_type);

namespace
{
// Unreferenced EA FESL Plasma association list and PlayNow/matchmaking static
// string-pointer tables emitted in this region's .data/.rdata
// (GOG .data 0x00BF1E1C..0x00BF1E90, .rdata 0x00AE581C..0x00AE594B).
static const char *s_plasmaAssociationLists[] = {
    "PlasmaMute",
    "PlasmaBlock",
    "PlasmaFriends",
    "PlasmaRecentPlayers",
};

static const char *s_playNowMatchmakingStrings[] = {
    "props.{games}.[]",
    "props.{games}",
    "lid",
    "gid",
    "fit",
    "avgFit",
    "resultType",
    "NOMATCH",
    "NOSERVER",
    "JOIN",
    "LIST",
    "CREATE",
    "CREATE_PROXY",
    "props.{A-",
    "}",
    "props.{availableServerCount}",
    "availableServerCount",
    "normal",
    "matchunusedserver",
    "ABSTAIN",
    "RANDOM",
    "ANY",
    "=,:{}",
};
} // namespace
