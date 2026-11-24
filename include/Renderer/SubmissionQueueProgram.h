#pragma once
#include <vector>
#include "ECBase/ECString.h"
#include "Renderer/SubmissionQueue.h"
#include "Renderer/SQObject.h"

namespace Renderer { class SubmissionGroup; }
namespace std {
template<> vector<void*>::vector(size_type);
template<> vector<unsigned>::vector(size_type);
template<> void vector<unsigned>::_Tidy() throw();
template<> void vector<unsigned>::push_back(const unsigned&);
}
#include "ECBase/ECDynArray.h"
namespace Core {
struct VectorHolder {
    template<class T> void VectorClear(bool);
};
}
#include "Renderer/SubmissionGroup.h"
namespace Renderer {
class SubmissionQueueProgram : public SubmissionQueue {
public:
    virtual void AddAll(void* items) { AddAllItems(items); }
    std::vector<unsigned> groupsA; // +0x08
    ECBase::ECString name; // +0x18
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
    bool LoadXml(const ECBase::ECString&); void UpdateFilteredPasses(); bool Load(void*,bool);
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
    Resources(ECBase::ECString* name, int kind) { Find(this, name, kind); }
    ~Resources() { Release(); }
    int Size();
    void* Data();
    void Release();
    static void Find(Resources* out, ECBase::ECString* name, int kind);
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
