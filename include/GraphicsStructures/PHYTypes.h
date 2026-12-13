#pragma once

namespace GraphicsStructures
{
// PHY shape codes used by ReadPHYShape (0x00589DB0) and SetShapeType (0x005AF600).
enum PhyShapeType
{
    kNoShape = -1,
    kSphereShape = 1,
    kBoxShape = 2,
    kCapsuleShape = 3,
    kConvexShape = 4,
    kMeshShape = 5,
    kClothShape = 6 // PHYToXMLBuilder::SetShapeCookedData (0x005AD940)
};

// PHYLoader::ReadPHYJoint (0x0058A550) dispatches the type-specific setters with these same codes.
enum PhyJointType
{
    kNoJoint = -1,
    kCylindricalJoint = 0,
    kD6Joint = 1,
    kDistanceJoint = 2,
    kFixedJoint = 3,
    kPointInPlaneJoint = 4,
    kPointOnLineJoint = 5,
    kPrismaticJoint = 6,
    kPulleyJoint = 7,
    kRevoluteJoint = 8,
    kSphericalJoint = 9
};
} // namespace GraphicsStructures
