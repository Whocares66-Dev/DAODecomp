# Function-local statics that the original had in plain data

Rule (measured with cl 14.00.50727.762 and the RTM compiler, all project flag variants): a function-local static is
always its own COMDAT `.data`/`.bss` section, which the linker places after the object's plain data. A const array
or an item that GOG places inside the plain run (between two plain globals or class statics of the object, or in the
object's front `.rdata` block) was therefore a class static, an external, or a file-scope variable in the original.

- `function-local-statics-evidence.tsv`: the candidates found by `tools/local_statics_evidence.py` (graded).
- `function-local-statics-request.tsv`: address, current library name, proposed name, evidence (one batch for the library).
- Internal (`static`) file-scope variables keep function bytes identical where an external class static would not
  (store scheduling in `PhysicsScene::Simulate`); class statics / namespace externals are used where bytes match.
