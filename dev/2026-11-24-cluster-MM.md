# Cluster MM: one real Messages::Message (2026-11-24)

## The class, from the exe

`include/Messages/Message.h`: 4 bytes (the vfptr), vftable 0x00AF0DDC, typeinfo 0x00BF0C0C.

| Slot | Member | Evidence |
|---|---|---|
| ctor | `Message()` 0x004D2070 | stores the vftable, `++s_instanceCount` (0x00C2BF4C) |
| ctor | `Message(const Message&)` 0x004D2080 | same, `ret 4` |
| 0 | `void* GetType()` 0x004D20B0 | `mov eax, &s_classInfo` (0x00BF0C2C) |
| 1 | `void* Clone() = 0` | `_purecall` in the base table |
| 2 | `void InitType()` | the base's entry is the folded `ret` 0x005BDCF0; subclasses' InitType link the ClassInfo and return nothing (GUI::DialogBoxClosedMessage::InitType 0x004B24D0 ends without setting eax; the copies that "returned" `&Message::s_classInfo` relied on eax happening to hold it, and still match as `void`) |
| 3 | `void vf0C()` | folded `ret` 0x005BDCF0 |
| 4 | `virtual ~Message()` 0x004D20A0 | `--s_instanceCount`; scalar deleting destructor 0x007FBE20 |
| 5 | `void Read(void* stream)` | folded `ret 4` 0x00455850; the subclasses' slot-5 overrides read their payload |

`include/Messages/GameMessage.h`: `GameMessage : Message` (typeinfo 0x00BF0BE8), no virtuals or data of its own,
implicit constructors, `s_classInfo` 0x00BF0C34. The guard of its inline GetType's local static stays modelled as
`struct GetType { static unsigned int s_guard; }` (as every copy had it): a pre-existing form, not new; the honest
form is an inline GetType whose local static every subclass's GetType/InitType expands, a later step.

## What moved

- 219 headers off their private `Message` copy (296 -> 77, the real header included), 115 off their private
  `GameMessage` (172 -> 58), plus 11 src files; the private `ClassInfo` copies in those headers are gone too.
- The subclasses' slot-5 overrides, named after each copy (`Read_UInt` 150, `vf14` 92, `Read`, ...), are all
  `Read(void* stream)`; `InitType` overrides return `void`; `GetType`/`Clone` overrides return `void*`.
- Measured over the 1,176 units reaching any copying header (every unit in that reach, master's own tree checked
  the same way): 2,492 -> 2,492 MATCH of 2,508, none worse, all compiling.

## Kept (77 headers, 26 src files), by cause

- **Copies with five slots (9 headers):** PrintToConsole, PrintToLogWindow, HideGUIScreen, LoadExternalSave,
  MakeDonation, Pause, PerformSecondaryActionOnTarget, ResumeGame, ShutDownToStartMenu. The copy lacks slot 5, so
  the derived class's first own virtual sits there; with the real base its vtable names shift one slot
  (CharGenGoBackMessage::Create's vftable reference). Each needs its derived virtual list re-read from its table.
- **Units whose private copies have another shape (about 65 headers reverted with them):** registration and
  HandleMessage units that define their own `GameMessage`/`ClassInfo` (a `ClassNode`, `GameMessage::GetType` as
  an out-of-class struct definition, `s_classInfo` as an int), GUI messages whose GetType returns
  `ClassInfo*` through `GUI::GUIMessage` (its own copy), a few with both `Read_UInt` and `Read` declared,
  `CallbackMessageBase`, and the `Messages`-renaming units. Each converts once its unit's private copy is
  rewritten (per-unit work) or GUIMessage gets a real header.
- The 8 `#define Messages` renaming units are unchanged.
- The five base-named folded bodies (`Messages::Message::Read_UInt` 0x007749C0, `Read_Int`, `Read_Bool`,
  `Read_UInt_UInt`, `Read_UInt_UInt_UInt`) keep their own private copy: they are subclasses' `Read` bodies the
  linker folded, filed upstream under the base's name.

Scripts: scratch/mm_*.py (survey, convert, pass2, check, compare, revert2).
