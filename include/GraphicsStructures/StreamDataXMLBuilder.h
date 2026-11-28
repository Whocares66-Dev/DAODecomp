#pragma once
#include <stdlib.h>
#include <wchar.h>
#include <xutility>
#include "XMLParser3000/XMLNodeBuilder.h"
#include "GraphicsStructures/XMLBuilder.h"

namespace GraphicsStructures
{
class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder
{
  public:
    virtual ~StreamDataXMLBuilder();                         // slot 0, 0x00587610
    virtual void ReadAttributes(const wchar_t **attributes); // override slot 1, matched, 0x00587440
    virtual void Finish();                                   // override slot 2, matched, 0x00586F20
    virtual void SetIsIndexData();                           // new slot 3, matched, 0x00587230
    virtual void SetHasSemantic();                           // new slot 4, matched, 0x00587240
    virtual void vf14(int value);                            /* new slot 5, not yet matched */
    virtual bool HasSemantic();                              // new slot 6, matched, 0x00587350
    virtual void vf1C(int value);                            /* new slot 7, not yet matched */
    virtual int vf20();                                      /* new slot 8, not yet matched */
    virtual bool IsSignaled();                               // new slot 9
    virtual void vf28(void *p);                              /* new slot 10, not yet matched */
    virtual void vf2C(int value);                            /* new slot 11, not yet matched */
    virtual int vf30();                                      // new slot 12, matched, 0x004F6A80
    virtual void vf34(int value);                            /* new slot 13, not yet matched */
    virtual int vf38();                                      /* new slot 14, not yet matched */
    virtual int vf3C();                                      /* new slot 15, not yet matched */
    virtual void vf40(int value);                            /* new slot 16, not yet matched */
    virtual void SetIndexType(int indexType);                // new slot 17, matched, 0x00587250
    virtual int vf48();                                      /* new slot 18, not yet matched */
    virtual void SetPrimitiveType(int primitiveType);        // new slot 19, matched, 0x00587260
    virtual void vf50();                                     /* new slot 20, not yet matched */
    virtual void *TakeVertexData();                          // new slot 21, matched, 0x00587360
    virtual unsigned int GetColumnCount();                   // new slot 22, matched, 0x004ECF70
    virtual int vf5C();                                      /* new slot 23, not yet matched */
    virtual void AddDataSize(int bytes);                     // new slot 24, matched, 0x00587370
    virtual int vf64();                                      /* new slot 25, not yet matched */
    virtual void SetLooping();                               // new slot 26, matched, 0x00587270
    virtual bool IsLooping();                                // new slot 27, matched, 0x00587380
    virtual void vf70(int value);                            /* new slot 28, not yet matched */
    virtual int GetFrequency();                              // new slot 29, matched, 0x00587390
    virtual void SetInstanced();                             // new slot 30, matched, 0x00587280
    virtual bool IsInstanced();                              // new slot 31, matched, 0x005873A0
    virtual void SetDword_0x5C(int value);                   // new slot 32, matched, 0x005873B0
    virtual void vf84();                                     /* new slot 33, not yet matched */
    virtual void EndElement(const wchar_t *name);            // override slot 5 of the table
                                                             // at +8, matched, 0x00586B20
    int ParseDataType(const wchar_t *name);
    int ParseUsage(const wchar_t *name);
    void ChooseCompactFormat();
    int ParsePrimitiveType(const wchar_t *name);
    int ParseIndexFormat(const wchar_t *name);
    static void SetFullPrecisionFromMeshName(void *resourceName);
    static bool s_fullPrecisionPositions;
    static void SetFullPrecisionPositions(bool enabled);
    static void ClearFullPrecisionPositions();
    StreamDataXMLBuilder(void *);
    StreamDataXMLBuilder();
    bool unk18, unk19;
    char unk1A, unk1B;
    int unk1C;   // +0x1C own, 2 files
    int unk20;   // +0x20 own, 2 files
    int unk24;   // +0x24 own, 2 files
    int unk28;   // +0x28 own, 2 files
    void *unk2C; // +0x2C own, 2 files; also: int unk2C (own, 2 files)
    int unk30;   // +0x30 own, 2 files
    int unk34;   // +0x34 own, 4 files
    union {
        int unk38;
        int primitiveType;
    }; // +0x38 own, 2 files; also: int primitiveType (own, 1 files)
    union {
        int unk3C;
        int dataSize;
    }; // +0x3C own, 2 files; also: int dataSize (own, 1 files)
    wchar_t *unk40; // +0x40 own, 2 files; also: wchar_t* unk40 (own, 1 files),
                    // void* unk40 (own, 1 files)
    int unk44;      // +0x44 own, 2 files
    int unk48;      // +0x48 own, 2 files
    int unk4C;      // +0x4C own, 2 files; also: int unk4 (own, 1 files)
    bool unk50;     // +0x50 own, 2 files; also: char unk50 (own, 2 files)
    char unk51;     // +0x51 own, 2 files
    char unk52;     // +0x52 own, 2 files
    char unk53;     // +0x53 own, 2 files
    int unk54;      // +0x54 own, 3 files
    bool unk58;     // +0x58 own, 2 files; also: char unk58 (own, 2 files)
    char unk59;     // +0x59 own, 3 files; also: ? unk59 (used, 1 files)
    char unk5A;     // +0x5A own, 2 files; also: ? tail (used, 1 files)
    char unk5B;     // +0x5B own, 2 files
    int unk5C;      // +0x5C own, 3 files
    char unk60;     // +0x60 own, 2 files
};
} // namespace GraphicsStructures
