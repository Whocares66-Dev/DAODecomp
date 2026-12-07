# q7 report
Commit: removal of body-less template<> declarations in CClientExoApp, CClientOptions, ConsoleFunc, GroupedInputMappings, InputBinding, InputMapper (daocheck: no DIFF/NOT FOUND on touched files).
Kept (proved needed): operator== decl in CClientOptions (its removal caused a name split), SoundOcclusionCache ECDynArray<CollisionOutputParameter> ctor decl (Query differs without it), ECDynArray<DisplayModeEntry>::s_default definition (data, not a declaration).
Not done: remaining files outside keep_q7 (given to u6), data rows, TU placement of unresolved files; no full-gate numbers (protocol forbids local builds). Baseline measured: lock .text 3873B/.rdata 1699B/.data 67B, shift0 320B, exe_accuracy 9.942%, measure_link 25771/19/0.
Caveat: unverified centrally; the CClientOptions operator== change after restoring was not re-linked.
