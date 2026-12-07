#pragma once
// Umbra::Commander: the occlusion library's callback interface (UMBRA.DLL; the
// exe imports its members, 0x00A1C678 on). The one declaration, merged from
// Renderer/EclipseUmbraCommander.h and Renderer/IPartitionUmbraCommander.h.
// Table: slot 0 the destructor, slot 1 command(unsigned int)
// (EclipseUmbraCommander overrides it). Data: unk4 at +4.
struct UserPointer;

namespace Umbra
{
class Matrix4x4;
class Vector3;
class Vector3i;
class Vector4;
namespace LibraryDefs
{
// The enumerators' names are not in the exe (see Library.h).
enum LineType
{
};
} // namespace LibraryDefs
class Commander
{
  public:
    class OcclusionQuery
    {
      public:
        int getIndex() const;
        bool getWaitForResult() const;
        void setResult(bool, int);
        // 0x00A1C75C..0x00A1C76E: the query's mesh, imported from UMBRA.DLL
        int getVertexCount() const;
        int getTriangleCount() const;
        const Vector3i *getTriangles() const;
        const Vector3 *getVertices() const;
    };
    class Instance
    {
      public:
        UserPointer *getUserPointer() const;
    };
    class Viewer
    {
      public:
        enum Handedness
        {
        };
        void getProjectionMatrix(Matrix4x4 &, Handedness) const;
        void getCellToCameraMatrix(Matrix4x4 &) const;
    };

    virtual ~Commander();
    virtual void command(unsigned int command);
    int unk4;

  protected:
    Commander();
    OcclusionQuery *getOcclusionQuery() const;
    const Instance *getInstance() const;
    const Viewer *getViewer() const;
    const char *getTextMessage() const;
    LibraryDefs::LineType getLine3D(Vector3 &, Vector3 &, Vector4 &) const;
};
} // namespace Umbra
