# Dirty headers D1 (2026-11-24)

Done: DeletingMap moved from Map.h to DeletingMap.h (the owner header; the unused non-template stub replaced by the template). Reach 284 units, no match lost (10 CCCreature/ItemLocation units fail to compile at baseline already). Dirty count 113 -> 112.

Tried and backed out:
- CGameObject.h using the real SmartData/Attribute.h unconditionally: 78 src files use the legacy Attribute (vf54, Get on unsigned int, ...); about 50 compile errors across reach 751 (vf54 missing in the real Attribute, InternalStorage base undefined where Attribute.h is reached before its policy headers, Attribute<ECString> S mismatches). Needs the real Attribute to gain vf54 and the include order fixed (F-core4), then the 78 files adjusted.
- IAttribute.h dropping its unused `#include "Stub.h"`: about 10 files use `Stub` only through it (Data/IAttribute.cpp, GUICrafting, CodexGroup, CClientExoApp_Initialize, Attribute_GetMemberName ...); each needs its own include of Stub.h first.
- One CResGFF.h: five copies exist (CExoGFF.h, Command.h, CResARE/IFO/LST.h) with different member subsets and ctor parameter types (wstring vs ECString); not started.
