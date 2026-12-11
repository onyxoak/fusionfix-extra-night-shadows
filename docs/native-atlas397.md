# Native atlas contract

Candidate397 development extends the inactive modern adapter. The legacy
installer remains intact. This is not a runtime-qualified combined release.

`FusionNativeAtlas397.hpp` discovers the full native layout routine and verifies
all repeated bindings:16 ultra-flag operands,17 cache-size operands,eight slot-size
and eight region operands,cache storage and the six-column constant. Live code
and the constant are checked before any metadata is accepted. The optional
generator reproduces checked-in instruction shapes from the official fixture;
normal builds need neither the generator nor its Python dependencies.

The read-only snapshot checks eight slot records (slot0 generates the static
cache;1..7 are live),sixteen cache entries and six atlas columns. It checks every
entry's size and UV rectangle,including entry15,and rechecks the bound pointers,
tile size and quality flag after reading. Zero/uninitialized,reset-raced,
unreadable or inconsistent data refuses admission without changing native data.
No native allocation loop,cache eviction,render pass or preference is replaced.
The runtime API is explicitly`AdmitMetadata`/`MetadataReady`: it does not certify
GPU textures,reset lifetime,shader binding or rendered contents. Those gates
remain mandatory before the modern installation transaction can enable lighting.

The offline x86 fixture executes the official layout body in owned memory for
six sizes and both ordinary/Ultra modes. Guard canaries verify that it writes
only the expected fields in8slot records and16cache entries. Mutating the last
cache entry,repeated bindings,column constant,live code or a pointer during the
snapshot is refused. This is not a graphics-device or gameplay test.

The separate read-only inspector was run against the authenticated modern
FusionFix-only game process. It validated the discovered immutable code and a
coherent native snapshot on the first attempt:1024-pixel cache/live tiles,
6144-pixel atlas,UltraOff,seven live slots and sixteen cache entries. No LS module
was loaded. This establishes the live metadata layout for that configuration;
it does not prove GPU execution or a visual improvement. No screenshot or scene
acceptance follows from this read.

`tools/runtime/ReadNativeAtlas397.cpp` authenticates executable path,process
creation,loaded module paths and the CE executable before bounded read-only
inspection. It takesPID,creationFILETIME,game executable and a new report path.
It usesPROCESS_QUERY_INFORMATION|PROCESS_VM_READ only;no injection,remote calls,
game-memory writes or graphics API calls. Permission failure must be reported;
do not bypass it or infer a successful read.

The source is[pinned FusionFix nightshadows.ixx](https://github.com/ThirteenAG/GTAIV.EFLC.FusionFix/blob/e9475a748b5d4c74de4e4a0e8858282ba648653f/source/nightshadows.ixx),
by ThirteenAG and contributors,GPL-3.0. Derived patterns retain that attribution.
Both fallback families,modern temporal shader data and native allocation must
still be integrated and runtime-tested before production changes.
