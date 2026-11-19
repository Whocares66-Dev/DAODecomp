namespace SmartData { class Attribute { public: int Get(); }; }
class CCCreature { public: int pad0[0xc00/4]; SmartData::Attribute tactics; };
class CClientExoApp { public: CCCreature* GetCreatureById(unsigned int id); };
extern CClientExoApp* g_clientExoApp;
class PartyTactics { public: static int Of(unsigned int id); };
// FUNCTION: 0x007AD0D0
int PartyTactics::Of(unsigned int id) { int r=0; CCCreature* c=g_clientExoApp->GetCreatureById(id); if(c) r=c->tactics.Get(); return r; }
