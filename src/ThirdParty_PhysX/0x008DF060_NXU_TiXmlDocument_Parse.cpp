#include "NXU/TiXmlString.h"
namespace NXU {
class TiXmlBase {
public:
    static char StringEqual(const char* p, const char* tag, bool ignoreCase, int enc);
};
struct TiXmlCursor { int row, col; TiXmlCursor() { row=col=-1; } };
struct TiXmlParsingData {
    TiXmlCursor cursor;
    const char* sp;
    int u38;
    __forceinline TiXmlParsingData(const char* p, int tab, int r, int c) : sp(p), u38(tab) { cursor.row = r; cursor.col = c; }
};




class TiXmlDeclaration {
public:
    char pad0[0x30];
    TiXmlString encoding;
};

class TiXmlNode {
public:
    virtual ~TiXmlNode();
    virtual void Print(void* cfile, int depth);
    virtual const char* Parse(const char* p, TiXmlParsingData* data, int enc);
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual TiXmlDeclaration* ToDeclaration();
    void LinkEndChild(TiXmlNode* node);
    volatile int row;
    volatile int col;
    char pad1[0xc];
    TiXmlNode* firstChild;
    char pad3[4];
    TiXmlString name;
    char pad2[8];

};

class TiXmlDocument : public TiXmlNode {
public:
    const char* Parse(const char* p, TiXmlParsingData* prevData, int enc);
    TiXmlNode* FUN_008DEA50(const char* p, int enc);
    void SetError(int err, const char* loc, TiXmlParsingData* data, int enc);
    bool error;
    int errorId;
    TiXmlString errorDesc;
    int unk38;
    int unk3c;
    int unk40;
    bool useMicrosoftBOM;
};

}

extern const char DAT_00aef1a4[];
extern const char DAT_00adff52[];

class TiXmlBase {
public:
    static const char* SkipWhiteSpace(const char* p, int enc);
};

// FUNCTION: 0x008DF060
const char* NXU::TiXmlDocument::Parse(const char* p, TiXmlParsingData* prevData, int enc)
{

    this->error = false;
    this->errorId = 0;
    this->errorDesc.assign(DAT_00adff52, 0);
    this->unk40 = 0;
    this->unk3c = 0;
    if (!p || !(*p)) {
        this->SetError(13, 0, 0, 0);
        return 0;
    }
    this->col = -1;
    this->row = -1;
    if (prevData) {
        this->row = prevData->cursor.row;
        this->col = prevData->cursor.col;
    } else {
        this->row = 0;
        this->col = 0;
    }
    int* loc = (int*)&row; TiXmlParsingData L(p, unk38, loc[0], loc[1]);
    *(TiXmlCursor*)(int*)&row = L.cursor;
    if (enc == 0 && p[0] && p[0] == (char)0xef && p[1] && p[1] == (char)0xbb && p[2] && p[2] == (char)0xbf) {
        enc = 1;
        this->useMicrosoftBOM = true;
    }
    p = ::TiXmlBase::SkipWhiteSpace(p, enc);
    if (!p) {
        SetError(13, 0, 0, 0);
        return 0;
    }
    while (p && *p) {
        TiXmlNode* node = FUN_008DEA50(p, enc);
        if (node) {
            p = node->Parse(p, &L, enc);
            ((TiXmlNode*)this)->LinkEndChild(node);
        } else break;
        if (enc == 0 && node->ToDeclaration()) {
            TiXmlDeclaration* d = node->ToDeclaration();
            const char* e = d->encoding.data();
            if (!*e) enc = 1;
            else if (TiXmlBase::StringEqual(e, "UTF-8", true, 0)) enc = 1;
            else if (TiXmlBase::StringEqual(e, DAT_00aef1a4, true, 0)) enc = 1;
            else enc = 2;
        }
        p = ::TiXmlBase::SkipWhiteSpace(p, enc);
    }
    if (!firstChild) {
        SetError(13, 0, 0, enc);
        return 0;
    }
    return p;
}
