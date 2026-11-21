#pragma once
#include <vector>

void __cdecl _invalid_parameter_noinfo();
namespace Renderer { class SubmissionGroup; }
namespace std {
// The address library records 0x004C3420 as std::operator+ with an LTCG
// __thiscall convention (lhs in ecx; result and rhs on the stack; ret 8).
// Its documented caller stand-in is a member of the wide string type.
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned length;
    unsigned capacity;
    basic_string();
    ~basic_string();
    basic_string operator+(const wchar_t*) const;
};
template<> vector<void*>::vector(size_type);
template<> vector<unsigned>::vector(size_type);
template<> void vector<unsigned>::_Tidy() throw();
template<> void vector<unsigned>::push_back(const unsigned&);
}
namespace ECBase { template<class T> class ECDynArray { public: void Clear(bool); }; }
namespace Core {
struct VectorHolder {
    template<class T> void VectorClear(bool);
};
}
namespace Renderer {
class SubmissionStage { public: void AddAffinityDirective(void*); };
class SubmissionGroup {
public:
    int pad[16];
    SubmissionGroup(); ~SubmissionGroup();
    void ClearObjects(); bool RemoveObject(void*); bool Classify(void*);
    bool HasIncludes(); SubmissionStage* AddClass(); void Render(void*);
};
class SQObject { public: int pad[3]; unsigned version; std::vector<void*> classes; void GetClasses(unsigned*, void***); };
class SubmissionQueue {
public:
    SubmissionQueue(int); virtual ~SubmissionQueue();
    virtual void AddAll(void*); virtual void Submit(void*)=0;
    virtual void Remove(void*)=0; virtual void Render(void*)=0; virtual void Clear()=0;
    int kind;
};
class SubmissionQueueProgram : public SubmissionQueue {
public:
    std::vector<unsigned> groupsA; // +0x08
    std::wstring name; // +0x18
    unsigned unk34, flags38; int unk3C;
    unsigned version; // +0x40: serial in the high word, revision in the low word
    std::vector<unsigned> groupsB; // +0x44
    std::vector<unsigned>* activeList; // +0x54
    static unsigned s_nextSerial;
    SubmissionQueueProgram(); virtual ~SubmissionQueueProgram();
    virtual void Submit(void*); virtual void Remove(void*);
    virtual void Render(void*); virtual void Clear();
    void BumpVersion(); void SetActiveList(unsigned); void RemoveObject(void*);
    void DeleteGroups(bool); void Classify(void*); SubmissionGroup* AddGroup();
    void Clear(bool); void RebuildFilteredPasses(); void Reset(); void MakeDefault();
    bool LoadXml(const std::wstring&); void UpdateFilteredPasses(); bool Load(void*,bool);
};
}

namespace Renderer {
class SubmissionGroupList {
public:
    int pad0;
    SubmissionGroup** first;
    SubmissionGroup** last;
};
}


namespace Renderer {
struct SubmissionQueueRange {
    int pad;
    void** first;
    void** last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};
}

namespace Renderer {
class SubmissionQueueGroup {
public:
    int pad0[4];
    std::vector<int> items;
};
}

namespace Renderer {
void* CreateAffinityDirective(int a, void* b);
}

extern int DAT_00AF046C;

class Resource;

class Resources {
public:
    Resource* resource;
    Resources(std::wstring* name, int kind) { Find(this, name, kind); }
    ~Resources() { Release(); }
    int Size();
    void* Data();
    void Release();
    static void Find(Resources* out, std::wstring* name, int kind);
};

class XMLParserBase {
public:
    virtual void vf00();
    virtual bool vf04();
};

namespace XMLParser2 {
XMLParserBase* __cdecl CreateXMLParser(void* buffer, unsigned int length);
}

namespace XMLParser2 {
void __cdecl DestroyXMLParser(XMLParserBase* parser);
}

namespace Renderer {
class SQProgramBuilderXML2 {
public:
    int pad0[0xf];
    unsigned unk40;
    SQProgramBuilderXML2(void* parser, void* program);
    virtual ~SQProgramBuilderXML2();
};
}
