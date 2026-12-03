/**
 * @file RTOS.h
 * @author Ben Marples
 */
// Typing -----------------------------------------
#include "stdatomic.h"
#ifndef RTOS_TYPES
#define RTOS_TYPES
typedef unsigned int RTOS_u32int;
typedef int RTOS_s32int;
typedef unsigned short RTOS_u16int;
typedef short RTOS_s16int;
typedef unsigned char RTOS_u8int;
typedef char RTOS_s8int;
typedef unsigned long long RTOS_u64int;
#ifndef NULL
#define NULL (void *)0
#endif // NULL
#endif // RTOS_TYPES

#ifndef RTOS_STRUCTURES
#define RTOS_STRUCTURES
// Basic type aliases -------------------------
typedef RTOS_u32int RTOS_task_handle;

// Enums --------------------------------------
typedef enum
{
    RTOS_TASK_STATE_READY,
    RTOS_TASK_STATE_RUNNING,
    RTOS_TASK_STATE_BLOCKED,
    RTOS_TASK_STATE_SUSPENDED,
} RTOS_TASK_STATE;

typedef enum
{
    RTOS_OK,
    RTOS_GENERIC,
    RTOS_OOM,
    RTOS_INVALID_OPPERATION,
} RTOS_err;

// Structures ---------------------------------
typedef RTOS_registers;   // NOT IMPLEMENTED
typedef RTOS_stack_frame; // NOT IMPLEMENTED

typedef struct RTOS_task_info
{
    RTOS_task_handle task_handle;
    void (*Task)(void *task_params);
    const char *Task_Name;
    void *Task_Params;
    RTOS_u32int Priority;
    volatile RTOS_TASK_STATE task_state;
} RTOS_task_info;

typedef struct RTOS_Task
{
    RTOS_task_info *info;
    RTOS_registers *regs;
    RTOS_stack_frame *sf;
} RTOS_Task;

#endif

// Interface --------------------------------------
// User Config
#ifdef USER_CONFIG
#include USER_CONFIG
#endif
// port interface
#ifdef RTOS_PORT_INTERFACE
#include RTOS_PORT_INTERFACE
#elif defined(RTOS_PREEMPTIVE)
#error "RTOS_PREEMPTIVE requires RTOS_PORT_INTERFACE (see Port Requirements)"
#endif
// Queue Implementation
#ifdef USER_QUEUE
#include USER_QUEUE
#endif
#ifndef USER_QUEUE
#include "../Queues/queue.h"
#endif // USER_QUEUE

// Configurations
// Task
#ifndef RTOS_MAX_CONFIG_NAME_LENGTH
#define RTOS_MAX_CONFIG_NAME_LENGTH 64
#endif // RTOS_MAX_CONFIG_NAME_LENGTH

#ifndef RTOS_MAX_PRIORITY
#define RTOS_MAX_PRIORITY
#endif // RTOS_MAX_PRIORITY

// Max queue capacity of number of tasks
#ifndef RTOS_MAX_QUEUE_CAPACITY
#define RTOS_MAX_QUEUE_CAPACITY 512
#endif // RTOS_MAX_QUEUE_CAPACITY

// Timing 
#ifndef RTOS_MAX_WAIT
#define RTOS_MAX_WAIT 4294967295
#endif // RTOS MAX WAIT

// Task Interface --------------------------------
#define RTOS_IMPLEMENTATIONS
#ifdef RTOS_IMPLEMENTATIONS
// Task Queues
static RTOS_u8int task_queue_data[RTOS_MAX_QUEUE_CAPACITY * sizeof(RTOS_Task)];
static Queue task_queue = {
    .data = task_queue_data,
    .dataSize = sizeof(task_queue_data),
    .writeIndex = 0,
    .readIndex = 0,
};

#endif
// Function signatures
// Initialisation
void RTOS_ISR_cb();
// Task
RTOS_task_info RTOS_task_create(void (*Task)(void *task_params), const char *Task_Name, void *Task_Params, RTOS_u32int Priority);
RTOS_err RTOS_task_yeild();   // NOT IMPLEMENTED
RTOS_err RTOS_task_suspend(); // NOT IMPLEMENTED
RTOS_err RTOS_task_resume();  // NOT IMPLEMENTED
RTOS_err RTOS_task_exit();    // NOT IMPLEMENTED

// Timer 
RTOS_u32int RTOS_get_ticks(); // NOT IMPLEMENTED
RTOS_err RTOS_delay(RTOS_u32int ticks); // NOT IMPLEMENTED
RTOS_err RTOS_delay_until();  // NOT IMPLEMENTED



// STB style Implementations ----------------------
#ifdef RTOS_IMPLEMENTATIONS

#endif