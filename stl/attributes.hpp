#pragma once

#define ALIGN(ALIGNMENT)        alignas(ALIGNMENT)
#define SECTION(SCETION_NAME)   [[gnu::section(#SCETION_NAME)]]
#define SUGGEST_INLINE          [[gnu::always_inline]] inline
#define ASM_LINKAGE             extern "C"

#define CACHE_LINE_SIZE         64
#define NEW_CACHE_LINE          alignas(CACHE_LINE_SIZE)

#define init_code               SECTION(.text.init)
#define init_data               SECTION(.data.init)

#define AUX_TYPE(classname)                             \
private:                                                \
classname(const classname&) = delete;                   \
classname(classname&&) = delete;                        \
classname& operator=(const classname&) = delete;        \
classname& operator=(classname&&) = delete;        


#define HIDE_DEFAULT_CONSTRUCTOR(classname)     \
private:                                        \
constexpr classname() = default;                \
public:                                         
