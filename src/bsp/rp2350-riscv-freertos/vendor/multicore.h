#ifndef MULTICORE_H
#define MULTICORE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


void launch_core1(void* core1_entry, void* sp);
void stop_core1(void);


#ifdef __cplusplus
}
#endif

#endif /* MULTICORE_H */