# Adopt verified headers in one file

Read your packet, the original file, the listed headers and the initial MSVC diagnostics. Other repository sources can show how callers use the real declarations. Edit only the assigned scratch copy of the source. Include each listed header, remove its duplicate stand-in, and reconcile virtual method names, return types and standard types with the header. Keep every function annotation and preserve its compiled bytes. For a consolidated class, preserve its own header include and class layout.

Run the assigned checker after each revision. Keep editing and checking until verification passes or the supplied check budget is spent. A final reply ends the run. Leave the working copy in scratch for coordinator verification and replacement.

The assigned checker saves each checked revision. A retry packet restores the highest-ranked saved revision and includes the previous diagnostics and notes.

Finish with one line `RESULT adopt:<repo-relative file> VERIFIED <checks>` or `RESULT adopt:<repo-relative file> GIVEUP <checks> <remaining diagnostic>`. In an API runner use the corresponding finish tool.
