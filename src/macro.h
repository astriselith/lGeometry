#pragma once

#ifndef __INLINING__
#define __INLINING__ 1
#endif


// Inlining in statement-level
#if __INLINING__
    #if defined(__clang__)
        #define inlining [[clang::always_inline]]
    #else
        #define inlining
    #endif
#else
    #define inlining
#endif