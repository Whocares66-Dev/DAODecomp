struct FeslBuf { char pad0[0x18]; int unk18; char pad1c[0xc]; int unk28; void Reset(); };
struct FeslObject : FeslBuf { void FUN_00424580(unsigned, unsigned); void FUN_00424690(const char*, const char*); };
typedef void (__thiscall *WriteAttrs)(void*, FeslObject*, const char*, const char*);
// Builds a lobby list request and writes its filters and favorites.
// FUNCTION: 0x00428D60
void __stdcall FUN_00428D60(FeslObject* out, char fav, char full, char priv, char closed, unsigned size, void* attrs, const char* player, const char* game, const char* playerUid, const char* gameUid)
{
 out->Reset();
 out->unk18 = 0x4c4c5354;
 out->unk28 = 3;
 out->FUN_00424580((unsigned)"FILTER-FAV-ONLY", fav != 0);
 out->FUN_00424580((unsigned)"FILTER-NOT-FULL", full != 0);
 out->FUN_00424580((unsigned)"FILTER-NOT-PRIVATE", priv != 0);
 out->FUN_00424580((unsigned)"FILTER-NOT-CLOSED", closed != 0);
 out->FUN_00424580((unsigned)"FILTER-MIN-SIZE", size);
 if (attrs) (*(WriteAttrs**)attrs)[22](attrs, out, "FILTER-ATTR-U-", "");
 out->FUN_00424690("FAV-PLAYER", player);
 out->FUN_00424690("FAV-GAME", game);
 out->FUN_00424690("FAV-PLAYER-UID", playerUid);
 out->FUN_00424690("FAV-GAME-UID", gameUid);
}

