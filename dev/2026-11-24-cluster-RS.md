# Cluster RS: ECResMan's Resource and ResourceSource (2026-11-24)

## Done

- **include/Resource.h** (new): the global `Resource`, 0x40 bytes, every field settled (structs.csv rows plus the
  constructor 0x004BE890), with all its library members and a `ResourceProcessor` interface (slot names INFERRED).
- **src/Resources/Resource.cpp** (new): Resource's own source file 0x004BE890..0x004BF060 in address order, 13
  functions; the 12 per-function files are gone (each carried a private Resource). The destructor 0x004BEAC0 is
  decompiled here for the first time: score 50 (below).
- **include/ECResMan/ResourceSource.h** rewritten on the real types: `name` is an ECString (its copy constructor is the
  pool string's 0x004C2510, its assignment ECString::operator= 0x004C2AB0); the resource map is the real
  `ECBase::ECHashMap<ECString*, Resource*>` (ECBase/ECHashMap.h) with `Find` 0x004CEF10 and `Remove` 0x004CEF80;
  NameList on `std::list<ECString>`; the private Resource, the fake basic_string specialization, the private ECHashMap
  and the ECString macro injection are gone. Layout as ResourceSource.cpp's offset asserts prove.
- **Its includers:** every `#define unk3A ...` / `#define pad1C ...` member injection and every `wstring`/`ECString`/
  `basic_string` rename wrapper around the header is gone (LoadTextures, AttachBlock, ErfSource::RequestRead, Empty,
  StartLoad, ReadHeader, Scan, ...); map helpers moved to the real ECHashMap API (Cursor/First/GetValue/Next,
  defaultKey/defaultValue). ResourceMap::Find/Remove, ResourceArray::Clear, TlkFile::Create, Resource's copy
  constructor, SetName and ReplaceBufferIfValid are on the real headers.
- **include/Resources.h**: its private Resource/ResourceSource/ResourceWrapper/ResourceIndex are gone; it includes
  Resource.h only (ResourceSource.h pulls in real <list>/<vector>/<hash_map>, which 20 of its includers' fake std
  can't sit beside; Resources.cpp includes it itself). Resources::SourceIsRim reads `resource->source->name` with
  EndsWithNoCase 0x004C0F10 (the old `wrapper->index.FUN_004C0F10`).
- **Resource::ReplaceBuffer returns bool** (ReplaceBufferIfValid 0x004E6550 returns its result with no conversion).
- **RIMSource's constructor 0x004CE270** now MATCHes (name-only on master): `name = *(const ECString*)path` is the
  ECString::operator= call the exe makes.

## Measured

195 files (every file reaching Resource.h, ResourceSource.h or Resources.h, plus every changed file) against an export
of master daaf7a938 checked the same way: master 287 of 300 MATCH, branch 288 of 301. Nothing stops compiling.

| Address | Master | Branch |
|---|---|---|
| 0x004CE270 RIMSource::RIMSource | name-only | MATCH |
| 0x004BEAC0 Resource::~Resource | not decompiled | 50 (new annotation) |
| 0x004CF690 DirectorySource::Scan | name-only | 741 (recorded exception) |

- **~Resource 0x004BEAC0 (50):** every instruction is the exe's except block placement: the exe puts the
  `FreeReadRequest()` else-branch of the read-request cancel after the `!borrowed` delete path and reloads the request
  through eax for the unlock. Tried: plain if/else, inverted condition, a switch (worse, 179), a reloaded local.
- **Scan 0x004CF690 (741):** master matched by bytes only inside a private string world (ResourceSource.h renamed
  wstring/char_traits/ECString around its include). On the real ECString the calls are now the exe's own
  (ECString::operator+ 0x004C3360/0x004C3420, EndsWithNoCase 0x004C0F10 on an ECString(".erf") temporary, which master
  failed on by name). What's left: the exe tail-merges the two AddSource calls (the directory branch pushes its
  arguments and jumps into the archive branch at `lea ecx,[esp+0xb4]`); here the merge happens one block later, as the
  second branch loads the manager pointer before its pushes and uses eax for the path's address.

## Not done

- **Resources.h's private CClientExoApp** and the five `#define GetGameMode()` files (0x007D2AA0, 0x007F0F50,
  0x006C1400, 0x00661C70, 0x006D96B0): not attempted.
- **ResourceSource.cpp** keeps its own view (it compiles alone, all MATCH). It needs `ECString::operator<` 0x00414600
  (thiscall, `compare(0, size, other) < 0`, ret 4) in ECString.h: a member there changes every ECString `<` in the
  program, so it's an ECString.h step with its full reach.
- **ResMan::FindResource 0x004C5C80** keeps a fake std::wstring/hash_map world and its private Resource.
- **Resource::FindProcessor / RegisterProcessor** keep private `s_processors` types (0x00C2C0DC); the real type is the
  processor map, unsettled.
- **ResourceMap::Add 0x004D0030** keeps its private pair/insert view.

## structs.csv rows

Resource is already in structs.csv except these (instructions from the constructor 0x004BE890 and members):

| Struct | Offset | Size | Type | Field | Evidence |
|---|---|---|---|---|---|
| Resource | sizeof | 0x40 | | | 0x004D02DB push 0x40 before operator new, then `call 0x004BE890` at 0x004D02FA (DirectorySource::Add) |
| Resource | 0x24 | 0x4 | ECResMan::ReadRequest* | request | 0x004BE8A3 mov [esi+0x24],eax (constructor); 0x004BEAEC mov eax,[esi+0x24] then `lea ecx,[eax+8]; call Mutex::Lock` (~Resource) |
| Resource | 0x38 | 0x2 | unsigned short | referenceCount | 0x004BE8D0 add word ptr [ecx+0x38],1 (AddReference); 0x004BF010 movzx eax,word ptr [ecx+0x38] (DropReference) |
| Resource | 0x3A | 0x1 | unsigned char | unk3A | 0x004BE8AD mov byte ptr [esi+0x3a],al (constructor) |
| Resource | 0x3B | 0x1 | bool | unk3B | 0x004BE8B0 mov byte ptr [esi+0x3b],al (constructor) |
| ECResMan::ResourceSource | 0x20 | 0x30 | ECBase::ECHashMap<ECString*,Resource*> | map | ResourceSource.cpp asserts offsetof(map)==0x20 and list at 0x50; ~ResourceSource 0x004E6D10 walks it |
| ECResMan::ResourceSource | 0x50 | 0x10 | std::vector<ECString> | list | as above |

ResourceSource +0x04 `name` is an ECString (pool string), not std::wstring: RIMSource's constructor assigns it with
ECString::operator=(const ECString&) 0x004C2AB0 after `lea ecx,[esi+4]` at 0x004CE2B9 (structs.csv).
