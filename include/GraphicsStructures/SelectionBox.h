#pragma once
#include "IGameRenderOperation.h"
#include "Math/VectorUA4f.h"

#include <windows.h>
#include <GraphicsStructures/VertexElement.h>

inline IGameRenderOperation::~IGameRenderOperation()
{
}

namespace GraphicsStructures
{
struct SelectionBoxVertex
{
    float x, y, z;
    union {
        struct
        {
            float w;
            unsigned char colorBgra[4];
        };
        int extra[2];
    };
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
class SelectionBox : public IGameRenderOperation
{
  public:
    virtual ~SelectionBox(); // slot 0, 0x00554FE0
    virtual void Execute();  // override slot 1, matched, 0x00554DA0
    virtual void Restore();  /* override slot 2, not yet matched, named after
                                MinimapRefreshOperation::Restore */
    __declspec(noinline) void ReleaseGraphics();
    void SetCorners(int *topLeft, int *bottomRight);
    __declspec(noinline) bool CreateGraphics();
    SelectionBox(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    SelectionBoxVertex vertices[5]; // +0x8 own, 3 files [width from tsv]; also:
                                    // GraphicsStructures::SelectionBoxVertex[5]
                                    // vertices (structs.csv, 1 files)
    void *materialInstance;         // +0x6C own, 4 files
    void *drawBatch;                // +0x70 own, 4 files; also: void* materialInstance (own, 1
                                    // files)
    void *vertexBuffer;             // +0x74 own, 3 files; also: void* drawBatch (own, 1 files)
    bool visible;                   // +0x78 own, 3 files
    char pad_0079[0x3];             // +0x79 to the end, unproven
};
} // namespace GraphicsStructures
