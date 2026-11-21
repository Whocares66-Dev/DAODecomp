namespace std {
class ios_base { public: void clear(int, bool); char pad[0x28]; void* rdbuf; };
class wostream {};
class wstringstream {
public:
 wstringstream(); ~wstringstream();
 int* vbtable; int unk4; wostream out; int pad[0x1f];
};
class wstring {
public:
 wstring(); wstring(const char*); ~wstring();
 void* FUN_004C4BE0(void*);
 wchar_t* ptr; unsigned size; unsigned capacity; wchar_t buf[8];
};
void operator<<(wostream&, const char*);
}
class OnlineFeatures { public: unsigned char HasAchievementByName(std::wstring*); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
struct FSCommandValue { int type, unk4; union { unsigned char value; int padding[2]; }; };
class GuiMovie { public: void SetFSCommandReturnValue(FSCommandValue*); };
class GuiFSCommand { public: static void HasAchievement(GuiMovie*, const char*); };
// FUNCTION: 0x007163D0
void GuiFSCommand::HasAchievement(GuiMovie* movie, const char* name) {
 std::wstring key(name);
 std::wstringstream ss;
 std::ios_base* ios = (std::ios_base*)((char*)&ss + ss.vbtable[1]);
 int state = ios->rdbuf ? 0 : 4; ios->clear(state, false);
 std::operator<<(ss.out, name);
 std::wstring s;
 s.FUN_004C4BE0(&ss);
 FSCommandValue ret;
 ret.type = 0;
 unsigned char has = EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(&s);
 ret.type = 2; ret.value = has;
 movie->SetFSCommandReturnValue(&ret);
}


