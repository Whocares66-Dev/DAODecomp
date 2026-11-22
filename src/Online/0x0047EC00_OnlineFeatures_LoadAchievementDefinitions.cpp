namespace std {
class string {
public:
    ~string();
    int pad0;
    union { char buf[16]; char* ptr; } data;
    unsigned size_, cap_;
    const char* c_str() const { return cap_ >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
    wstring();
    ~wstring();
    string FUN_004C3AE0();
    int pad0;
    wchar_t* data;
    char buf[12];
    unsigned size_, cap_;
};
}
class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool GetStringByRowId(unsigned rowId, unsigned key, std::wstring* out);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual bool GetIntByIndices(int row, int col, int* out);
};
class GdaStore { public: C2DASource* FindTable(unsigned tableId); };
struct CRules { int pad0; GdaStore* gdaStore; };
extern CRules* g_rules;
class FeslBuffer {
public:
    void FUN_00437540(const char* source);
    char value[0x44];
};
class FeslTextOwner { public: void SetText(const char* s); };
class AchievementSink { public: virtual void vf00(FeslBuffer* list, int count); };
class OnlineFeatures {
public:
    void LoadAchievementDefinitions(void* sink);
    int pad0[0x140/4];
    FeslBuffer definitions[400];
};
// FUNCTION: 0x0047EC00
void OnlineFeatures::LoadAchievementDefinitions(void* sink)
{
    if (sink) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x10c);
        if (table) {
            int count = table->vf14();
            if (count > 400) count = 400;
            int i = 0;
            unsigned rowId = -1;
            int okCount = 0;
            std::wstring name;
            std::wstring description;
            if (count > 0) {
            FeslBuffer* row = definitions;
            do {
                if (table->GetIntByIndices(i, 0, (int*)&rowId) &&
                    table->GetStringByRowId(rowId, 0xbb263395, &name) &&
                    table->GetStringByRowId(rowId, 0x781b98a7, &description) &&
                    rowId <= 399 && name.size_ < 32) {
                    row->FUN_00437540(name.FUN_004C3AE0().c_str());
                    ((FeslTextOwner*)row)->SetText(description.FUN_004C3AE0().c_str());
                    ++okCount;
                    ++row;
                }
                ++i;
            } while (i < count);
            }
            ((AchievementSink*)sink)->vf00(definitions, okCount);
        }
    }
}


