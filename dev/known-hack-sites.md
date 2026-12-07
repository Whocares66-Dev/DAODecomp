# Known hack sites kept in src/Conversation and src/Save

Each site below was tried on its own: the barrier/volatile/noinline token was removed in a copy of the file and the
per-function daocheck result (match, score, size, original size, byte diffs) compared with the unmodified file.
A site is listed when removing it changes at least one function. Sites whose removal changed nothing were removed
(tools: a per-site try script; removal verified per function again after applying).

| file | kind | site (text) |
|---|---|---|
| src/Save/SaveLoadLookAt.cpp | volatile | `static_cast<volatile float &>(eyeOffsetRotation.w) = 1.0;` |
| src/Save/SaveLoadLookAt.cpp | volatile | `static_cast<volatile float &>(neutralOffset.w) = 1.0;` |
| src/Save/SaveLoadLookAt.cpp | volatile | `((volatile float &)eyeOffsetRotation.w) = one;` |
| src/Save/SaveLoadLookAt.cpp | volatile | `((volatile float &)neutralOffset.w) = one;` |
| src/Conversation/CAmbientDialogManager.cpp | noinline | `inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)` |
| src/Conversation/CConversation.cpp | barrier | `(value == DeactivateOnStart && (_ReadWriteBarrier(), true)))` |
| src/Conversation/CConversation.cpp | barrier | `(value == DeactivateOnEnd && (_ReadWriteBarrier(), true)))))` |
| src/Conversation/CConversation.cpp | noinline | `template __declspec(noinline) bool std::vector<unsigned int>::empty() const;` |
| src/Conversation/CConversation.cpp | noinline | `template <> inline __declspec(noinline) ECBase::ECDynArray<Conversation::Participant>::ECDynArray(unsigned int` |
| src/Save/SaveGame.cpp | volatile | `static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)` |
| src/Save/SaveGame.cpp | volatile | `AddOffset(*(volatile int *)&blockOffset, GetFieldOffset(static_cast<volatile Gff4::Field *>(f))),` |
| src/Save/SaveGame.cpp | noinline | `template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();` |
| src/Save/SaveGame.cpp | noinline | `template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | volatile | `void SaveLoadProxy::ReadMetaClass(Gff4::StructReader reader, void *destLocString, unsigned int *volatile outCl` |
| src/Save/SaveLoadProxy.cpp | volatile | `int kind = saves.At(0, static_cast<SaveFileInfo **const volatile &>(saves.storage.first))->saveType.Get();` |
| src/Save/SaveLoadProxy.cpp | volatile | `volatile bool done = false;` |
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();` |
| src/Save/SaveLoadProxy.cpp | noinline | `inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()` |
| src/Save/SaveLoadProxy.cpp | noinline | `inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(` |
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) std::vector<SaveLoadProxy::SaveEntry>::~vector();` |
| src/Save/SaveLoadProxy.cpp | noinline | `template <> inline __declspec(noinline) bool DefaultSet<int>::Contains(const int *key)` |
| src/Save/SaveLoadProxy.cpp | noinline | `template <> inline __declspec(noinline) void DefaultSet<int>::Insert(const int *value)` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_WriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | volatile | `static __forceinline float RoundFloat(volatile float x)` |
| src/Conversation/Cutscene.cpp | volatile | `return &((EC::Cutscene::Actor::ClipRecord *volatile &)arr.RawFirstRef())[i];` |
| src/Conversation/Cutscene.cpp | volatile | `__forceinline double TimeValue(const volatile float &x)` |
| src/Conversation/Cutscene.cpp | volatile | `((Graphics::IBaseObject *volatile &)model)->SetOrientation(&quaternion);` |
| src/Conversation/Cutscene.cpp | volatile | `volatile float &fraction = scalar.value;` |
| src/Conversation/Cutscene.cpp | volatile | `void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile float *)&zero.x = 0.0f;` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile float *)&clipTravelOrientation.w = pf[3];` |
| src/Conversation/Cutscene.cpp | volatile | `int tgt = *(volatile int *)&crustTarget;` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile unsigned int *)&gadRotationListOffset + 4,` |
| src/Conversation/Cutscene.cpp | volatile | `float z = Gff4::ReadFloat((void *volatile &)gadPositionData, gadPositionListOffset + 4 + (positionStart + 2) *` |
| src/Conversation/Cutscene.cpp | volatile | `rotation.x = Gff4::ReadFloat((void *volatile &)gadRotationData, gadRotationListOffset + 4 + rotationStart * 4)` |
| src/Conversation/Cutscene.cpp | volatile | `unsigned offset = *(volatile unsigned *)(entry + 4);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void NoiseVector::resize(size_type);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void CurveVector::resize(size_type);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<void *>::push_back(void *const &);` |
| src/Save/SaveLoadLookAt.cpp | volatile | `static_cast<volatile float &>(eyeRotation.w) = 1.0; and ((volatile float &)eyeRotation.w) = one;  (kept as a pair)` |
