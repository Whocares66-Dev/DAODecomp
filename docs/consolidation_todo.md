# For header consolidation

Matched files whose declarations should change when classes move into shared headers. The bytes are already right;
these are about the source telling the truth.

- Stand-in types that are SDK types (addr-lib-agent, 2026-11-19, from PhysX 2.8.1's headers and the engine's calls):
  - 0x0081C970: `ActorRef*` is an `NxActor*`.
  - 0x0081C770, 0x0081C790: `Shape*` is an `NxShape*`.
  - 0x00837D60: `IPhysicsControllerShape*` is an `NxCapsuleController*`.
- Return types: `CClientExoApp::GetObjectById`, `GetCreatureById`, `GetItemById` return `CCObject*`, `CCCreature*`
  and `CCItem*`; matched files declaring them as returning `int` compile to the same bytes but should use the classes.
- `std::wstring`: 40 different stand-ins before the LocString prototype (include/StdWString.h); files using the
  real `<string>` vs a stand-in need one choice (see the LocString prototype report in git history, 2026-11-19).
- `ScriptBackend` does not exist (addr-lib issue #16, 2026-11-19): its 104 functions belong to ScriptVariableTable, CCParty, CCCreatureStats and others, by what their callers put in ecx. 270 matched files mention it; the upstream sync sends back those whose names went stale, and the rest (a `ScriptBackend` stand-in struct used to make offsets line up) need the real classes when consolidated.
