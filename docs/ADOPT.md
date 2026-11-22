# Adopt verified headers in one file

## Header assignments

For an `adopt:include/...` assignment, edit only the assigned scratch header. The packet names each verified declaration to adopt. Include its canonical header, remove the local definition, and preserve the owning class, its layout and any helpers its callers use. Resolve the first compiler diagnostic, then run the assigned `tools/source_check.py` command again. It compiles a C++ includer and checks the owning class when one exists.

The coordinator builds a fresh include tree from the installed files. VC8 identifies the direct and transitive dependents with `/showIncludes` and the translation unit's own flags. Function files must still match in daocheck. Class sources, including the owner, must pass classcheck and retain their previously passing size, vftable, slot and RTTI evidence. A failed check leaves the installed header intact. The diagnostic and attempted checks are recorded in `build/consolidate/adopt-headers.jsonl`.

Run `python tools/adopt.py --headers` for the mechanical pass. The compiler include map is cached in `build/consolidate/include-map.json`. Changed translation units and users of changed headers are traced again. If a filed SDK source needs a missing sibling header to complete its trace, the map records the companion from the original function packet or a uniquely resolved PhysX SDK header under `sdk_recovery`. Filing checks still use the normal compiler flags. The adoption queue discovers remaining headers from the current declarations. A later verification of a base class makes copies in earlier consolidated headers eligible.

## Source assignments

Read your packet, the original file, the listed headers and the initial MSVC diagnostics. Other repository sources can show how callers use the real declarations. Edit the assigned scratch source and, when required, the packet-listed scratch copies of verified headers or class sources. For another verified class, write its qualified name to `class-files.txt` in your job directory, one class per line, and run the assigned checker to check out the files. Keep their repository-relative paths and each class's existing annotations. Include each listed header, remove its duplicate stand-in, and reconcile virtual method names, return types and standard types with the header. Keep every function annotation and preserve its compiled bytes. For a consolidated class, preserve its own header include and class layout.

A member type, virtual signature, inline body or declaration order may need to change. The checker searches the scratch headers first. At filing, the coordinator rebases the edits and verifies every class function, vftable, RTTI and size check, every source including the header directly or transitively, and the adopted source. The class edits and the adoption land together. A conflict or broken dependent is recorded in the next packet.

Run the assigned checker after each revision. Keep editing and checking until verification passes or the supplied check budget is spent. A final reply ends the run. Leave the working copy in scratch for coordinator verification and replacement.

The assigned checker saves each checked revision. A retry packet restores the highest-ranked saved revision and includes the previous diagnostics and notes.

Finish with one line `RESULT adopt:<repo-relative file> VERIFIED <checks>` or `RESULT adopt:<repo-relative file> GIVEUP <checks> <remaining diagnostic>`. In an API runner use the corresponding finish tool.
