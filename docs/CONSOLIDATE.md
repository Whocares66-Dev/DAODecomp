# Consolidate one class

Work from the repository root. Read your packet and the original matched functions it lists. Edit the two scratch paths named in the packet. Keep the draft source's relative include of its header. Keep every FUNCTION annotation and its body in the class source. Reconcile the proven declarations into one header using the class hierarchy, base offsets, vtable slot order, and size evidence. Include verified dependencies. Preserve compiler flags and use real SDK types where known.

Run the assigned classcheck command after each revision. Inspect the function, vtable, RTTI and size results. Keep editing and checking until verification passes or the supplied check budget is spent. A final reply ends the run. Leave your candidate in scratch. The coordinator verifies it and files the source and header together.

The assigned checker saves each checked revision. A retry packet restores the highest-ranked saved revision and includes the previous diagnostics and notes.

Finish with one line `RESULT class:<qualified name> VERIFIED <checks>` or `RESULT class:<qualified name> GIVEUP <checks> <remaining diagnostic>`. In an API runner use the corresponding finish tool.
