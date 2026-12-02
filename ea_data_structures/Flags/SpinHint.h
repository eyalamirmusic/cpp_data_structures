#pragma once

#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace EA
{
//Hint to the CPU that the calling thread is in a spin-wait loop.
//Emits PAUSE on x86 / ISB on AArch64 (matching Rust's core::hint::spin_loop) /
//YIELD on 32-bit ARM; no-op on unknown targets.
//AArch64 avoids YIELD because it is a NOP on non-SMT cores (Apple M-series,
//most Cortex-A/Neoverse), while ISB stalls briefly the way PAUSE does.
//C++ has no portable spelling for this as of C++23, so the platform
//dispatch is encapsulated here and nowhere else in the library.
//ARM64EC defines _M_X64 too, so it is checked first to take the ISB path.
inline void spinHint() noexcept
{
#if defined(__aarch64__) || defined(_M_ARM64) || defined(_M_ARM64EC)
#if defined(_MSC_VER)
    __isb(_ARM64_BARRIER_SY);
#else
    __asm__ __volatile__("isb sy" ::: "memory");
#endif
#elif defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
#if defined(_MSC_VER)
    _mm_pause();
#else
    __builtin_ia32_pause();
#endif
#elif defined(__arm__) || defined(_M_ARM)
#if defined(_MSC_VER)
    __yield();
#else
    __asm__ __volatile__("yield" ::: "memory");
#endif
#endif
}
} // namespace EA
