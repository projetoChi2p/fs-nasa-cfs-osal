#ifndef SIO_H
#define SIO_H

#define SIO_BASE 0xD0000000UL

#define SIO_CPUID              (*(volatile uint32_t*)(SIO_BASE + 0x000))
#define SIO_SPINLOCK(n)        (*(volatile uint32_t*)(SIO_BASE + 0x100 + (n)*4))
#define SIO_RISCV_SOFTIRQ      (*(volatile uint32_t *)(SIO_BASE + 0x1A0UL))

#define SIO_FIFO_ST       (*(volatile uint32_t *)(SIO_BASE + 0x50))
#define SIO_FIFO_WR       (*(volatile uint32_t *)(SIO_BASE + 0x54))
#define SIO_FIFO_RD       (*(volatile uint32_t *)(SIO_BASE + 0x58))

#define SIO_FIFO_ST_VLD   0x00000001 /* RX FIFO Not Empty */
#define SIO_FIFO_ST_RDY   0x00000002 /* TX FIFO Not Full */

#endif /* SIO_H */