# tu5/qa report (partial)
Commit 91a95f3b92: removed 7 body-less template<> member declarations in FxAnim/FxAnimCurveKeys/FxArchive/FxBone; per-file daocheck MATCH counts unchanged (36/5/51/13, 0 diffs).
Kept: FxActor.cpp `template <> void FxList<FxActor*>::RemoveAll();` - it is a forward declaration of a real explicit specialization defined later in the file (removal gives C2908).
Not done: TU placement of the unresolved DirtySDK/LogitechLCD/etc. files, data rows (no baseline ledger run under the new protocol).
Baseline (3a4160cb63, before protocol change): exe_accuracy TOTAL 864,617 B (9.942%); shiftmatch shift0 320 B, shifted 302,016 B; lock result not captured. No post-change numbers (full runs stopped per protocol).
