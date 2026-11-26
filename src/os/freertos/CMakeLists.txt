include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc)

set(FREERTOS_BASE_SOURCES
    src/os-impl-common.c
    src/os-impl-queue.c
    src/os-impl-binsem.c
    src/os-impl-countsem.c
    src/os-impl-mutex.c
    src/os-impl-console.c
    src/os-impl-idmap.c
    src/os-impl-task.c
    src/os-impl-timebase.c
    src/os-impl-errors.c
    src/os-impl-dirs.c
    src/os-impl-file.c
    src/os-impl-filesys.c
    src/os-impl-clock.c
    src/os-impl-heap.c
)

#if(NOT DEFINED CUSTOM_FREERTOS_FILESYSTEM)
#    message(FATAL_ERROR "You must set CUSTOM_FREERTOS_FILESYSTEM for your BSP in arch_build_custom.cmake and provide your own OS_FreeRTOS_FileSysAPI_Impl_Init implementation.")
#endif()

set(FREERTOS_TODO_SOURCES
    todo/os-impl-module.c
    todo/os-impl-network.c
    todo/os-impl-sockets.c
)

# Add portable code
set(FREERTOS_IMPL_SOURCES
    ../portable/os-impl-console-bsp.c
)

# @FIXME Disable shell (see VxWorks implementation)
list(APPEND FREERTOS_IMPL_SOURCES
    ../portable/os-impl-no-shell.c
)

# @FIXME Disable module loading (see VxWorks implementation)
list(APPEND FREERTOS_IMPL_SOURCES
    ../portable/os-impl-no-loader.c
    ../portable/os-impl-no-symtab.c
)

# @FIXME Disable network and sockets (see VxWorks implementation)
list(APPEND FREERTOS_IMPL_SOURCES
    ../portable/os-impl-no-network-gethostid.c    # non-implemented OS_NetworkGetID_Impl (split from os-impl-no-network.c in cFS Draco)
    ../portable/os-impl-no-network-gethostname.c  # non-implemented OS_NetworkGetHostName_Impl
    ../portable/os-impl-no-sockets.c    # non-implemented versions of all socket APIs
    ../portable/os-impl-no-condvar.c    # non-implemented versions of all condition variables APIs
    ../portable/os-impl-no-loader.c     # non-implemented versions of all module subsystem APIs
    ../portable/os-impl-no-select.c     # non-implemented versions of all module subsystem APIs
)

# APIs added upstream in cFS Draco, not implemented on FreeRTOS yet
list(APPEND FREERTOS_IMPL_SOURCES
    ../portable/os-impl-no-rwlock.c               # readers-writer locks -> OS_ERR_NOT_IMPLEMENTED
    ../portable/os-impl-pthread-no-affinity-np.c  # task affinity -> 1 core, OS_ERR_NOT_IMPLEMENTED (no pthread dependency despite the name)
    ../portable/os-impl-no-file-allocate.c        # OS_FileAllocate -> OS_ERR_NOT_IMPLEMENTED (neither Xilinx MFS nor FatFs can pre-allocate), as on RTEMS/VxWorks
)

add_library(osal_freertos_impl OBJECT
    ${FREERTOS_BASE_SOURCES}
    ${FREERTOS_TODO_SOURCES}
    ${FREERTOS_IMPL_SOURCES}
)
