# Long-tail wave handoff (2026-11-29, interrupted by quota)

Branch `agy/long-tail`, HEAD `046151180f`. Tree clean, `lint.py --strict` 0/0/0.

## Committed this session (all byte-matched, owning TUs fully matching)

| Address | Function | TU |
|---|---|---|
| 0x00A5BAD0 | CDataArrays::ReadFromSave | src/Game/CDataArrays.cpp |
| 0x007B8600 | GUIPaperdoll::RefreshPaperCreature | src/GUI/GUIPaperdoll.cpp |
| 0x007BE490 | GUIPaperdoll::WriteCharFile | src/GUI/GUIPaperdoll.cpp (201/201) |
| 0x00A27D10 | GTextureD3D9Impl::InitTexture | src/GUI/GTextureD3D9Impl.cpp |
| 0x005D3750 | CRoom::LoadRml | src/World/CRoom.cpp |
| 0x00A59980 | RIMTree::ReadFromStruct | src/Resources/RIMTree.cpp |
| 0x0056B500 | Morph::NodeInfo::WriteXML (last engine 0x*.cpp, merged) | src/Rendering/Morph.cpp |
| 0x0056FA20 | Morph::Write | src/Rendering/Morph.cpp |
| 0x00561E30 | ObjectNodeEmitterBlueprint::FinishLoading | src/Rendering/AgeMap.cpp |
| 0x0057BF30 | SpriteParticle::Update | src/Rendering/SpriteParticle.cpp |
| 0x0057C7B0 | SpriteParticle::UpdateOrientation | src/Rendering/SpriteParticle.cpp |
| 0x00866E00 | D3DGraphicsDriverManager::FitCreationParametersToMode | src/Rendering/D3DGraphicsDriverManager.cpp |
| 0x00A67D80 | AnimModelLods::ReleaseCurrentModel | src/Animation/AnimModelLods.cpp |

Known side effect: `ObjectNodeEmitterBlueprint.h` now types `unk1D4` as `ECDynArray<AgeMapKey>`, so
`0x00561B10` (its constructor) reports one *name-only* reference problem (0 bytes differ): the exe's
COMDAT at 0x00561A90 is named `std::vector<?>::vector(unsigned int)` in the address library while we emit
`ECDynArray<AgeMapKey>::ECDynArray`. Fix by reconciling the name, not the code.

## Still open (43 engine/middleware + 6 excluded OSS)

Best recorded scores (`scratch/<ADDR>/best.cpp`). Notes in each `scratch/<ADDR>/notes.md`.

- Within 10 bytes: 0x00440390 (2), 0x00445900 (2, DirtySDK lea-from-const), 0x00A4D1F0 (3; header patch
  removes `volatile PathBase::tailLength`), 0x00A1E3D0 (5), 0x006701B0 (7), 0x0042F4C0 (7, ebx/eax swap),
  0x004EE9B0 (8), 0x007703F0 (4 in TU; target/party GSCopy slot order), 0x007F1A40 (8; two-store order in
  SkipLine, all 24 field-store permutations tried), 0x005D0950 (9).
- 10-50: 0x00A42B10 (12 with non-static `IsInWrappedRange`; full TU still 185), 0x00445660 (13),
  0x00446280 (14), 0x00666F10 (16), 0x00444430 (17), 0x0044A690 (25), 0x00429C00 (26), 0x0071C310 (26),
  0x007531C0 (30), 0x007F1EF0 (33), 0x0043D650 (41).
- Larger: 0x00A08E60 63, 0x00A48900 125, 0x007EDC60 133, 0x00A1E70A 136, 0x00504F10 138, 0x00A1BE80 241,
  0x006048B0 268, 0x00463E40 278, 0x00420510 341, 0x00809F50 376, 0x007FB570 529, 0x0068E250 729,
  0x005405E0 734, 0x0084F550 867, 0x00944C90 915, 0x00505150 992, 0x0057D940 1535, 0x0093DF70 1639,
  0x0099F520 1722 (regressed from 1599 after header updates), 0x0044CD90 2651, 0x00828400 3962,
  0x00A301B0 4759.

### Progress recovered from the 16 interrupted workers

A first re-score checked only `best.cpp`/`candidate.cpp` and missed this. A full scan of all 1,259 probe
files those workers touched found these improvements, now promoted to `scratch/<ADDR>/best.cpp`
(previous best kept as `best.prev.cpp`) and re-verified in place:

| Address | Before | Now | Source probe |
|---|---|---|---|
| 0x00A48900 AreaGridEntry::Load | 125 | **9** | `_k_c3_origin_copy.cpp` |
| 0x0044CD90 ProtoSSLParseCertificate | 2651 | **299** | `test_iA2.cpp` |
| 0x0099F520 GFxFontManager::FindOrCreateHandle | 1722 | **1394** | `probe_work/meter_1/unit.cpp` |
| 0x0084F550 FacialAnimationPlayer::ApplyPose | 867 | **785** | `my_work/v4fade_vol.cpp` (uses `volatile`: clean up before integrating) |
| 0x0068E250 GameModeDialog::ShowLine | 729 | **714** | `forensics/diag_u9_fvec.cpp` |
| 0x007FB570 FilteredGroupedItemView::Refresh | 537 | **529** | `best.cpp` (uses `volatile`/`_ReadWriteBarrier`: clean up) |

No other probe beat its recorded best (all scores: `scratch/_rescore.json`).

## Next steps
1. Resume decompilation waves on the lists above (start with the within-10 tier).
2. `tools/link/build_objs.py --set plain --jobs 18` + `tools/link/measure_link.py plain --jobs 8`.
3. Naming / clang-tidy pass on files touched this session.
