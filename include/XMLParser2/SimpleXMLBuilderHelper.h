#pragma once

struct Stub {
    void* ClearDword_0x0();
};

class Resources {
public:
    Resources() { ((Stub*)this)->ClearDword_0x0(); }
    ~Resources() throw() { Release(); }
    static Resources Find(void* name, int type);
    Resources& operator=(const Resources& other);
    void Release() throw();
    void* Data();
    int Size();
    void* ptr;
};

namespace XMLParser2 {
class SimpleXMLBuilderHelper {
public:
    virtual ~SimpleXMLBuilderHelper();  // slot 0, 0x008521B0

    SimpleXMLBuilderHelper(void* name, bool fromResources);
    void* unk4;  // +0x4 own, 3 files; also: int unk04 (base-of-matched, 3 files)
    Resources unk8;  // +0x8 own, 2 files [width from tsv]; also: int unk08 (base-of-matched, 3 files), int unk8 (base-of-matched, 1 files)
    void* unkC;  // +0xC own, 1 files; also: int unk0C (base-of-matched, 3 files), XMLParserBase* unkC (base-of-matched, 1 files)
};
}



