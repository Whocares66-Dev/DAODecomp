#pragma once
// Umbra::Commander: the occlusion library's callback interface (UMBRA.DLL; the
// exe imports its members, 0x00A1C678 on). The one declaration, merged from
// Renderer/EclipseUmbraCommander.h and Renderer/IPartitionUmbraCommander.h.
// Table: slot 0 the destructor, slot 1 command(unsigned int)
// (EclipseUmbraCommander overrides it). Data: unk4 at +4.
struct UserPointer;
struct Vector3;
struct Vector4;
struct Matrix4x4;

namespace Umbra
{
class Commander
{
  public:
    class OcclusionQuery
    {
      public:
        int getIndex();
        bool getWaitForResult();
        void setResult(bool, int);
        // 0x00A1C75C..0x00A1C76E: the query's mesh, imported from UMBRA.DLL
        unsigned int getVertexCount();
        unsigned int getTriangleCount();
        void *getTriangles();
        void *getVertices();
    };
    class Instance
    {
      public:
        UserPointer *getUserPointer();
    };
    class Viewer
    {
      public:
        void getProjectionMatrix(Matrix4x4 *, int);
        void getCellToCameraMatrix(Matrix4x4 *);
    };

    Commander();
    virtual ~Commander();
    virtual void command(unsigned int command);
    int unk4;

    OcclusionQuery *getOcclusionQuery();
    Instance *getInstance();
    Viewer *getViewer();
    const char *getTextMessage();
    void getLine3D(Vector3 *, Vector3 *, Vector4 *);
};
} // namespace Umbra
