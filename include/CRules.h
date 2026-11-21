#pragma once

class C2DASource {
public:
    virtual ~C2DASource();
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowId(unsigned int row, unsigned int column, float* out) = 0;
    virtual bool GetIntByRowId(unsigned int row, unsigned int column, int* out) = 0;
    virtual bool GetBoolByRowId(unsigned int row, unsigned int column, unsigned char* out) = 0;
};

class GdaStore {
public:
    char pad0[0x34];
    GdaStore();
    ~GdaStore();
    C2DASource* FindTable(unsigned int tableId);
    void LoadEnvironmentTables();
    void Load();
};

class Container12 {
public:
    int unk0;
    Container12();
};

class PlaceableStateTableCache : public Container12 {
public:
    PlaceableStateTableCache() {}
    ~PlaceableStateTableCache();
    void PurgeUnused();
};

class CRules {
public:
    virtual ~CRules();  // slot 0, 0x00A2CE50
    static bool __stdcall GetStringByRowId(int tableId, int rowId, int columnId, void* outString);
    void PurgeUnused();
    void Load();
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
    bool GetBool(int table, unsigned int row, unsigned int column, unsigned char* out);
    int FindRow(unsigned int tableId, unsigned int key);
    static float GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
    CRules();
    GdaStore* gdaStore;  // +0x4 own, 60 files; also: int unk4 (own, 1 files), ? gdaStore (used, 1 files)
    PlaceableStateTableCache* unk8;  // +0x8 own, 5 files
};
