#pragma once

#include "./gmalloc.h"

namespace gstd {
    inline void* malloc(size_t n) {
        return gstd_malloc(n);
    }

    inline void* aligned_alloc(size_t alignment, size_t size) {
        return gstd_aligned_alloc(alignment, size);
    }

    inline void* memalign(size_t alignment, size_t size) {
        return gstd_memalign(alignment, size);
    }

    inline void* calloc(size_t nitems, size_t size) {
        return custom_gstd_calloc(nitems, size);
    }

    inline void* realloc(void* p, size_t newsize) {
        return custom_gstd_realloc(p, newsize);
    }

    inline void free(void* p) {
        gstd_free(p);
    }
}
