#pragma once
namespace std {
class wstring {
public:

    wstring();
    ~wstring();
    wstring& operator=(const wstring&);

    wchar_t pad[14];
    bool empty() const { return *(const unsigned int*)((const char*)this + 20) == 0; }
    const wchar_t* c_str() const { return *(const unsigned int*)((const char*)this + 24) >= 8 ? *(wchar_t* const*)((const char*)this + 4) : (const wchar_t*)((const char*)this + 4); }
};
}
namespace Graphics {
class MaterialLogicBlock {
public:
    virtual ~MaterialLogicBlock();
    virtual void GetMemoryFootprint(int*, int*);
    void* SelectTechnique(void*);
    void VisitShaders(void*);
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
class MaterialSemantic : public IMemoryFootprint {
public:
    MaterialSemantic();
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int*, int*);
    __int64 GetCategories();
    int GetTechnique();
    void SetTechniqueTree(void*);
    void SelectTechnique();
    void NotifyPasses(void*);
    void AddCategories(unsigned int, unsigned int);
    void RemoveCategories(unsigned int, unsigned int);
    bool Validate();
    void SetCategories(const std::wstring&);
    static int NameToId(const void*);
    static int NameToId(const std::wstring&);
    void SetName(const std::wstring&);
    static int s_nextInstanceId;
    static int s_nextNameId;
    std::wstring name;

    union { MaterialLogicBlock* unk20; void* techniqueTree; };
    union { int unk24; void* technique; };
    int instanceId;
    int unk2C;
    union { __int64 unk30; unsigned long long categories; struct { unsigned int categoriesLow, categoriesHigh; }; struct { unsigned int categoriesLo, categoriesHi; }; };
    bool unk38;
    unsigned char pad39[3];
    int id;
};
}






