#include "../../include/Physics/IPhysicsScene.h"

// COMDAT: 0x00821410 is the out-of-line copy of the inline Physics::IPhysicsScene destructor (Physics/IPhysicsScene.h:
// `mov [ecx], vftable; ret`), and 0x00821420 its scalar deleting destructor; both are emitted with PhysicsScene's unit
// (src/Physics/PhysicsScene.cpp, the user of IPhysicsScene's vftable 0x00B26E4C) and come from the link, not from a
// body here.
// FUNCTION: 0x00821410
// FUNCTION: 0x00821420
