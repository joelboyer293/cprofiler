# CProfiler
- The profiler can record a maximum number of events specified at initialization with `void cprofiler_create(uint64_t n_events)`. This will allocate memory through an arena that can hold all events on top of other runtime data.
- `CPROFILER_FRAME_START()` is called every frame to distinguish between the call stack of different frames.
- `CPROFILE(const char* label)` is called at the start of any scope that needs to be profiled.
- `CProfilerNode* cprofiler_get_call_tree()` looks at the events recorded to build the call tree, then `char* cprofiler_get_call_tree_str(CProfilerNode* tree_root)` gives the formatted string of the call tree. Both the tree and the string are allocated on an arena that is cleared on every `cprofiler_get_call_tree()` call. Therefore, rebuilding the tree overwrites the old data.
- `void cprofiler_destroy()` will free the memory of the profiler.

- This is a single-file header library, include it in every compilation unit that needs it, and `#define CPROFILER_IMPLEMENTATION` only once in any compiled file.
- The only dependency is the C standard library.