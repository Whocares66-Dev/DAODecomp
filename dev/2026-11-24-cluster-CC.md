# Cluster CC: Command.h with the ScriptVariableNames headers (2026-11-24)

Unit-first, against a fresh check of master 5aa97428b over every unit reaching the five headers (97 units, 139
functions; `scratch/cc/survey.py`, `check.py`): MATCH 122 -> 137, name-only 17 -> 2, none worse, all compile. No
renaming `#define` or `namespace std` block added; three pre-existing private helpers retyped from the private
string to `ECBase::ECString` (`LocalString` x2, `DefaultText`), not new.

## Headers

| Header | State | Reach (units) |
|---|---|---|
| `ScriptVariableNames/String.h` | done: its private `std::wstring` and `ECString` copies gone; includes `ECBase/ECString.h` | 33 |
| `ScriptVariableNames/Entry.h` | done: `GetName()` returns `const ECBase::ECString&` | 33 |
| `ScriptVariableKey.h` | done: real `ECString`; forward-declares the table (it holds only a pointer) | 31 |
| `ScriptVariableNames.h` | done: `entries` is `ECBase::ECDynArray<Entry*>`; its fake `std::vector`/`_Vector_iterator`/`std::map` are gone | 33 |
| `Command.h` | done but for one copy: its private `std::wstring`, `std::vector`, `operator+`, `LocString` and `Gff4::Template` are gone (strings and Template forward-declared) | 68 |

- `ScriptVariableNames` +0x4014 is INFERRED storage (`char group[0x20]`): the destructor 0x004E95B0 erases a
  `std::map<unsigned int, ?>` there (0x004E9370, head at +0x4018) and destroys an array at +0x4024 (0x004E8550); the
  constructor 0x004E9520 builds both (0x004E9300, 0x004E9480). Nothing decompiled uses it; settle it with the
  constructor and destructor.
- `Command.h` keeps `class RootedFile { int AddTemplate(void*); }`: `Gff4/RootedFile.h` still declares its own
  `std::vector`, so it can't sit beside the real `Gff4/Template.h`. It also keeps `Gff4::BlockRef`, `CDataArrays` and
  `CResGFF`, which have no header of their own yet (class phase; X3 asked for a shared `Gff4/BlockRef.h`).
- `CommandPool.h` (49 units through Command.h's users) is untouched: its private `ECDynArray`/`std::vector` and its
  `#if defined(Command)` dual mode still stand. Its users' `#define vector/Command` renames around it stay.

## Units

- Now MATCH (were name-only): NameEntryPool::ReleaseAllEntries, ScriptVariableKey::ScriptVariableKey 0x004E8750,
  ScriptVariableKey::NameEquals_wstring and GetName (ScriptVariableKey.cpp), GETLOCALRESOURCE, ClientScript
  GET/SETLOCALSTRING, ReadFromListField17000, ReadFromSaveFixedList, ReadFromSave, Command::GetIconName (both files),
  Command::BuildSaveTemplate, CCObject::LoadFromStruct.
- Command::GetDisplayName 0x00744A80 MATCH on the real string: `L"?(" + name + L")"` goes through the free
  `ECBase::operator+(const wchar_t*, const ECString&)` 0x004C35F0 then `ECString::operator+(const wchar_t*) const`
  0x004C3420, and the `+ ")"` of the second branch through `ECString(const char*)` 0x004C4140 and
  `operator+(const ECString&) const`. That free operator is declared in Command.cpp for now: it belongs in
  ECString.h (one line; measure ECString.h's reach when it moves, since it changes overload resolution for every
  `L"..." + ECString`).
- Command::BuildSaveTemplate builds its fields through a forceinline `AddField(id, Gff4::FieldType(type))` helper, as
  the matched SaveGame builders do.
- ScriptVariableTable::WriteToSaveFixedList 0x00704BA0 and FindVariable 0x00702D50 keep their private arrays: the exe
  reloads the array start for every element (no CSE), which the real `ECDynArray` doesn't give (on it they score 789
  and 181). WriteToSaveFixedList's private array now sits on the real `std::vector` base (its specializations use
  `_Myfirst`/`_Mylast`); FindVariable is unchanged. Per-function rewrites.
- 0x004E8750 lost its `#define std key_std`; 16 units lost renames of `std`/`wstring`/`vector`/`Template` around
  Command.h that no longer had a purpose. `CSSubActionHandler_Swing` keeps an unbalanced `wstring` rename (left).
- `ScriptVariableNames::Entry::NameEquals_wcharptr` keeps a `const_cast` because ECString.h declares
  `operator==(const wchar_t*)` non-const (for its owner: make it `const`).

## For addr-lib

- 0x004C35F0 (ID 4565, unnamed): `ECBase::operator+(const wchar_t*, const ECBase::ECString&)`. cdecl (result, text,
  string): an empty result for a null text, else `std::operator+` 0x004C26B0 into a temporary assigned into the
  result (0x004C1270). Caller: Command::GetDisplayName 0x00744A80 (twice).
