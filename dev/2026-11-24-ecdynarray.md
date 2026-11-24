# 2026-11-24: ECDynArray's constructors, destructor and Clear from the exe (step 4)

Baseline: the full check of master 952b2da8f (build/out/check-952b2da8f.jsonl). Measuring script:
scratch/ecdyn/reach_check.py (the units that include the given headers, transitively, against that baseline).

## Settled

| Member | In the exe | Evidence |
|---|---|---|
| `ECDynArray(unsigned int count)` | out of line, one COMDAT per element type; an empty vector, then `resize(count)` when `count > 0` | 0x0046C3B0 (Math::Float4), 0x0040D670 (ECString), 0x0040D610 (unsigned int): MATCH from the header's body. VC8's own `vector(size_type)` builds through `_Construct_n` (`_Buy` + `_Ufill`) and never calls `resize`, so every function of this shape is ECDynArray's: 107 in the library, about 80 of them named `std::vector<T>::vector` (dev/to-addr-lib-2026-11-24-ecdynarray.tsv). |
| `ECDynArray(const ECDynArray&)` | out of line; an empty vector, then `vector::operator=` | 0x004AC430 (ECString) MATCH. ECDynArray<Math::VectorUA4f> 0x004F3720 calls 0x004F33D0 (library: ECDynArray<VectorUA4f>::Assign) instead: that element's own assignment, per type. |
| `Clear(bool release)` | out of line; `clear()` and swap with an empty vector, or `resize(0)` | 0x00634F20 (unsigned int) is this body. ECDynArray<Math::Float4>::Clear 0x00507F00 inlines `erase` where our compile calls it (score 146): per-type inlining, left to that function's own file. |
| `~ECDynArray()` | not a function of its own: callers call `vector::_Tidy` (0x0046C760 for 4-byte elements, 0x00576630 ...) | Kept out of line (no `inline`): its COMDAT body is `_Tidy` inlined, which ICF folds with `_Tidy` itself, so a call to it binds to the `_Tidy` address. Made inline instead (`~ECDynArray() {}`), cl inlines `_Tidy` into the caller and 6 functions in the reach differ (TaskGroup, InputWord, HttpManager, CTlkTable, RIMTreeManager x3). `throw()` on it: 3 worse. No out-of-line ECDynArray destructor exists in the exe: the four the library names so are a GraphicsStructures::Array destructor shape (data at +0, `__ehvec_dtor`, array cookie) or a subclass's (0x00770FA0: DeleteAll then `_Tidy`). |
| `_Tidy() throw()` | out of line in the exe; nothing to add to ECDynArray.h | With the destructor out of line, no unit in the reach needs a `_Tidy` specialization; ~LightStatePool's tail (two `_Tidy` calls, no EH state stores between) comes out right with it. |

## Reach

ECDynArray.h and SimpleXMLBuilder.h, transitively: 211 units, MATCH 411 -> 412.
- Better: SimpleXMLBuilder EndElement 0x00852280 and StartElement 0x00852370.
- Worse: SimpleXMLBuilder's constructor 0x008522E0, now name-only: its `stack(0)` calls 0x0040D670, the
  ECDynArray<ECString> count constructor, which the library names `std::vector<ECBase::ECString>::vector`. The stand-in
  matched by declaring the wrong name. It matches once the rename lands.

## The kept headers

- **XMLParser2/SimpleXMLBuilder.h: done** (75b4476e3).
  - Real ECString and ECDynArray<ECString>.
  - `empty`, `pop_back` and `push_back` of `vector<ECString>` are explicit specializations, out of line as in the exe.
  - StartElement pushes the name through the implicit conversion to `const ECString&`: a named local brings a /GS
    buffer, and an explicit `ECString(...)` reuses eax.
- **FontBuilderXML2's constructor 0x0055D450:** the same name: it calls 0x0040D670. Nothing to change in the source.
- **Renderer/LightStatePool.h: kept.** On the real header, 3 of 7 match (7 of 7 on master's stand-in).
  - Its loop calls `size()` out of line (0x0067D390, one body for 4-byte elements) while the element access inlines the
    count.
  - Making `GetOrDefault` compute the count itself loses ReleaseAll too.
  - Release, Grow and Acquire need their own per-function work.
  - It's not the destructor: ~LightStatePool's two `_Tidy` calls come out right.
- **ScriptCache.h: kept.**
  - Its constructor 0x00A2EFD0 calls 0x00577F50, an ECDynArray count constructor (in the list).
  - Its destructor's `_Tidy` 0x00576630 is the out-of-line-destructor model above.
  - Its units are entangled with Resources.h (dirty, ready) and a `#define vector` rename in LoadModuleIFO, so it goes
    with Resources.h.
- **Gff4/Template.h: not this cause.** R2 measured that the save-struct units destroy Template locals where the exe
  destroys nothing: a std::vector question, not ECDynArray's.
- **SmartData/TokenPath.h: not this cause.** `c_str()` isn't inlined in TokenPath's constructor.

## Next

- 190 functions in 161 units fail on an ECDynArray name: their private vector copies are named `X::vector<>` where the
  exe has `ECBase::ECDynArray<T>`. Mostly `s_default` (241 references), `Back`, `GetRange` and the count constructor.
  Moving them onto this header is the next ECDynArray job.
- The renames in dev/to-addr-lib-2026-11-24-ecdynarray.tsv, for addr-lib-agent through the coordinator.
