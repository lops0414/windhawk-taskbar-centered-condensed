// utils/redirect.hpp - route Wh_Log through the asynchronous logger.
//
// The guard is the stock macro's own guard, copied verbatim: the same InternalWh_IsLogEnabled check
// on the same module pointer. That keeps one control point - the mod's log flag - so turning logging
// off means log() is never called at all: no worker thread, no queue, no formatting. No separate
// compile-time switch, nothing else to keep in sync.
//
// The macro is undefined first because windhawk_api.h already defines it.
#undef Wh_Log
#define Wh_Log(...)                                     \
    do {                                                \
        if (::utils::logging_enabled()) {               \
            ::utils::log(__VA_ARGS__);                  \
        }                                               \
    } while (0)
