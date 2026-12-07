# tu5/u1 report
Commit f13767800d: removed 39 body-less `template<>` declarations (Journal 30, Store 3, Inventory 2, Equipment 1,
ItemRepository 1, Money 1, PlotItems 1). Proof: tools/daocheck.py on each file, every annotated function still MATCH;
lint --strict clean. Per PROTOCOL no full build/link/lock was run (an initial baseline build was killed).
Left: MeleeRing.cpp (5 specializations; removing the `list<unsigned int>::push_back` declaration makes MeleeRing::Claim
differ, 560 vs 562 bytes), EffectList s_default (a definition, not body-less), the body-ful `template<>` specializations
in Journal/Inventory/Store/MeleeRing (not examined for removal).
Left unresolved: GameConstants.cpp (intervening definition, no proof), Vector4fDistance2D.cpp (split from
CProjectileManager at an exe boundary; uses __m128 which disables custom register conventions TU-wide, so the split is
plausibly forced).
Data rows: not started (needs coordinator's fresh ledger). No header changes requested.
