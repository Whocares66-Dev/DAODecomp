#ifndef INC_GEDGEAA_H
#define INC_GEDGEAA_H

#ifndef GFC_NO_FXPLAYER_EDGEAA

#include "GContainers.h"
#include "GCompoundShape.h"

class GEdgeAA;

const GCoordType G_IntersectionEpsilonAA = (GCoordType)0.01f;

class GEdgeAA
{
  public:
    enum AA_Method
    {
        AA_OuterEdges,
        AA_AllEdges,
        AA_AllTriangles
    };

    struct VertexType
    {
        GCoordType x, y;
        int id;

        VertexType()
        {
        }
        VertexType(GCoordType x_Arg, GCoordType y_Arg) : x(x_Arg), y(y_Arg), id(-1)
        {
        }
    };

    struct EdgeType
    {
        unsigned v1, v2;
        unsigned tri;
    };

    enum EdgeSatusFlags
    {
        EdgeModified = 1,
        TrapezoidEmitted = 2
    };

    struct MeshTriType
    {
        unsigned iniVer[3];
        unsigned newVer[3];

        unsigned startEdge;

        int adjTri[3];

        int extVer[3];

        char edgeStat[3];

        int style;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

    struct TrapezoidType
    {
        unsigned v1, v2, v3, v4;
    };

    static GCoordType GetIntersectionMiterLimit()
    {
        return 10.0f;
    }

    void RemoveAll();
    void AddVertex(const GPointType &v);
    void AddTriangle(unsigned v1, unsigned v2, unsigned v3, unsigned style);
    void ProcessEdges(GCoordType width, AA_Method aaMethod);
    void SortTrianglesByStyle();

    unsigned GetNumVertices() const
    {
        return Vertices.size();
    }
    const VertexType &GetVertex(unsigned iArg) const
    {
        return Vertices[iArg];
    }

    unsigned GetNumTriangles() const
    {
        return Triangles.size();
    }
    const TriangleType &GetTriangle(unsigned iArg) const
    {
        return Triangles[iArg];
    }

    GCoordType TriangleCrossProduct(const TriangleType &triArg) const
    {
        return GMath2D::CrossProduct(Vertices[triArg.v1], Vertices[triArg.v2], Vertices[triArg.v3]);
    }

  private:
    struct EdgeIdxLess
    {
        const GPodBVector<VertexType> &Vertices;
        const GPodBVector<EdgeType> &Edges;

        EdgeIdxLess(const GPodBVector<VertexType> &vArg, const GPodBVector<EdgeType> &eArg)
            : Vertices(vArg), Edges(eArg)
        {
        }

        const EdgeIdxLess &operator=(const EdgeIdxLess &)
        {
            return *this;
        }

        bool operator()(unsigned aArg, unsigned bArg) const
        {
            const EdgeType &eaVar = Edges[aArg];
            const EdgeType &ebVar = Edges[bArg];
            if (eaVar.v1 != ebVar.v1)
                return eaVar.v1 < ebVar.v1;
            return eaVar.v2 < ebVar.v2;
        }
    };

    struct EdgeLess
    {
        const GPodBVector<VertexType> &Vertices;
        const GPodBVector<EdgeType> &Edges;

        EdgeLess(const GPodBVector<VertexType> &vArg, const GPodBVector<EdgeType> &eArg) : Vertices(vArg), Edges(eArg)
        {
        }

        const EdgeLess &operator=(const EdgeLess &)
        {
            return *this;
        }

        bool operator()(unsigned aArg, const EdgeType &ebArg) const
        {
            const EdgeType &eaVar = Edges[aArg];
            if (eaVar.v1 != ebArg.v1)
                return eaVar.v1 < ebArg.v1;
            return eaVar.v2 < ebArg.v2;
        }
    };

    struct TriangleLess
    {
        const GPodBVector<VertexType> &Vertices;

        TriangleLess(const GPodBVector<VertexType> &vArg) : Vertices(vArg)
        {
        }
        const TriangleLess &operator=(const TriangleLess &)
        {
            return *this;
        }

        bool operator()(const TriangleType &aArg, const TriangleType &bArg) const
        {
            int sa1Var = Vertices[aArg.v1].id;
            int sa2Var = Vertices[aArg.v2].id;
            int sb1Var = Vertices[bArg.v1].id;
            int sb2Var = Vertices[bArg.v2].id;
            if (sa1Var != sb1Var)
                return sa1Var < sb1Var;
            if (sa2Var != sb2Var)
                return sa2Var < sb2Var;
            return Vertices[aArg.v3].id < Vertices[bArg.v3].id;
        }
    };

    int adjacentTriangle(int triIdxArg) const
    {
        return MeshTriangles[triIdxArg >> 2].adjTri[triIdxArg & 3];
    }

    const VertexType &triangleVertex(unsigned triIdxArg) const
    {
        return Vertices[MeshTriangles[triIdxArg >> 2].iniVer[triIdxArg & 3]];
    }

    const VertexType &triangleVertex(unsigned triIdxArg, unsigned verIncArg) const
    {
        unsigned idxVar = VertexIdx[(triIdxArg & 3) + verIncArg];
        return Vertices[MeshTriangles[triIdxArg >> 2].iniVer[idxVar]];
    }

    unsigned triangleNewVerIdx(unsigned triIdxArg) const
    {
        return MeshTriangles[triIdxArg >> 2].newVer[triIdxArg & 3];
    }

    unsigned triangleNewVerIdx(unsigned triIdxArg, unsigned verIncArg) const
    {
        unsigned idxVar = VertexIdx[(triIdxArg & 3) + verIncArg];
        return MeshTriangles[triIdxArg >> 2].newVer[idxVar];
    }

    static unsigned triangleNextIdx(unsigned idxArg, unsigned incArg)
    {
        return (idxArg & ~3) | VertexIdx[(idxArg & 3) + incArg];
    }

    int findAdjacentTriangle(unsigned ei) const;
    void buildAdjacencyTable();
    bool buildEdgesFan(unsigned triIdx);
    void calcIntersectionPoint(GCoordType width, GCoordType lim, unsigned start, unsigned end, GCoordType *x,
                               GCoordType *y) const;
    GCoordType trianglePerimeterSquare(const MeshTriType &tri) const;
    void correctCrossIntersection(const VertexType &iniVer, const MeshTriType &tri, unsigned triVerIdx,
                                  VertexType *newVer, GCoordType width) const;

  private:
    static const unsigned VertexIdx[6];

    GPodBVector<VertexType> Vertices;
    GPodBVector<EdgeType> Edges;
    GPodBVector<MeshTriType> MeshTriangles;
    GPodVector<unsigned> EdgeIdx;
    GPodBVector<int> FanEdges;
    GPodBVector<unsigned> TmpStarVer;
    GPodBVector<TriangleType> Triangles;
};

#endif
#endif
