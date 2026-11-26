#ifndef CPU_H
#define CPU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


#define read_csr(csr)                                    \
    ({                                                         \
        uint32_t __val;                                        \
        __asm volatile("csrr %0, " #csr : "=r"(__val));       \
        __val;                                                 \
    })

#define write_csr(csr, val)                              \
    ({                                                         \
        uint32_t __val = (uint32_t)(val);                      \
        __asm volatile("csrw " #csr ", %0" :: "r"(__val));    \
    })

#define set_csr(csr, val)                                \
    __asm volatile("csrs " #csr ", %0" :: "r"((uint32_t)(val)))

#define clear_csr(csr, val)                              \
    __asm volatile("csrc " #csr ", %0" :: "r"((uint32_t)(val)))


#ifdef __cplusplus
}
#endif

#endif /* CPU_H */