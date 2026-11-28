class FeslBuf
{
  public:
    void Reset();
};
class FeslObject : public FeslBuf
{
  public:
    char pad[0x18];
    unsigned unk18;
    char pad1[0xc];
    unsigned unk28;
    void FUN_00424580(const char *, unsigned);
    void FUN_00424690(const char *, const char *);
};
// Initializes a Fesl request with game and player filters.
// FUNCTION: 0x0042D4B0
void __stdcall FUN_0042D4B0(FeslObject *p, unsigned lid, int type, bool fav, bool full, bool priv, bool closed,
                            unsigned minsize, void *attrs, const char *player, const char *game, int gid,
                            unsigned count, const char *playeruid, const char *gameuid)
{
    p->Reset();
    p->unk18 = 0x474c5354;
    p->unk28 = 3;
    p->FUN_00424580("LID", lid);
    switch (type)
    {
    case 0:
        p->FUN_00424690("TYPE", "G");
        break;
    case 1:
        p->FUN_00424690("TYPE", "P");
        break;
    }
    p->FUN_00424580("FILTER-FAV-ONLY", fav != 0);
    p->FUN_00424580("FILTER-NOT-FULL", full != 0);
    p->FUN_00424580("FILTER-NOT-PRIVATE", priv != 0);
    p->FUN_00424580("FILTER-NOT-CLOSED", closed != 0);
    p->FUN_00424580("FILTER-MIN-SIZE", minsize);
    if (attrs)
    {
        typedef void(__thiscall * Method)(void *, FeslObject *, const char *, const char *);
        (*(Method **)attrs)[22](attrs, p, "FILTER-ATTR-U-", "");
    }
    p->FUN_00424690("FAV-PLAYER", player);
    p->FUN_00424690("FAV-GAME", game);
    if (gid > 0)
        p->FUN_00424580("GID", gid);
    p->FUN_00424580("COUNT", count);
    p->FUN_00424690("FAV-PLAYER-UID", playeruid);
    p->FUN_00424690("FAV-GAME-UID", gameuid);
}
