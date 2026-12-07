# q9 report
- Commit: removed 60 body-less template<> declarations in GASArrayObject, GASFunctionObject, GASObject, GFxFontResource, GFxShape, GFxStyledText, GFxTextField, GFxTextStyleManager (the last four, GFxStyledText, GFxShape, GFxTextField, were reassigned to u8 after editing).
- Kept: GFxFontCompactor.cpp ReadUInt30 __declspec(noalias) decl (removing it made 0x009D75A0 differ).
- Baseline 3a4160cb63: exe_accuracy TOTAL 864,617 B (9.942%), shiftmatch shift0 320 B, lock check rc 0. After: full measure_link identical 25770/19/0 differs apart from the restored item; no after exe_accuracy/lock (protocol change stopped full builds).
- Not done: template<> with bodies (explicit specializations in GFxFontResource etc.), unresolved-file TU placement, data rows. Data findings: Proto vftable rows (-8 B each after GAS*Proto vftables): GOG has b0374100 00000000 after the GRefCountBase secondary vftable; cause not yet identified.
- Header needs: none identified.
