/**
 * @file RTOS.h
 * @author Ben Marples
 */
// dev
#include "RTOS_PORT_INTERFACE_TEMPLATE.h"

// Typing -----------------------------------------
// #include "stdatomic.h"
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
    union 
    {
        RTOS_u32int wake_tick;
    };
    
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

#ifndef RTOS_MAX_DELAY_LIST_CAPACITY
#define RTOS_MAX_DELAY_LIST_CAPACITY RTOS_MAX_QUEUE_CAPACITY
#endif //RTOS_MAX_DELAY_LIST_CAPACITY

// Timing 
#ifndef RTOS_MAX_WAIT
#define RTOS_MAX_WAIT 4294967295
#endif // RTOS MAX WAIT

// Task Interface --------------------------------
#define RTOS_IMPLEMENTATIONS
#ifdef RTOS_IMPLEMENTATIONS
// Tick Timer
static RTOS_u32int RTOS_interal_tick;
// Task Queues
static RTOS_u8int task_queue_data[RTOS_MAX_QUEUE_CAPACITY * sizeof(RTOS_Task)];
static Queue task_queue = {
    .data = task_queue_data,
    .dataSize = sizeof(task_queue_data),
    .writeIndex = 0,
    .readIndex = 0,
};

static RTOS_Task* delay_arr[RTOS_MAX_DELAY_LIST_CAPACITY];

#endif
// Function signatures
// Initialisation
void RTOS_tick();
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

/**
 * @brief Advance the RTOS clock by one tick. Hook this to your periodic timer ISR.
 *
 * This is the only function the user must call from an interrupt. It does the
 * time-keeping work for the scheduler and, in preemptive mode, asks the port
 * for a context switch if one is needed. It never switches context itself.
 *
 * On each call it:
 *  1. Increments the tick counter (RTOS_tick_t). Wraparound is expected and
 *     handled; all internal comparisons are wrap-safe.
 *  2. Wakes every task whose RTOS_delay / RTOS_delay_until time or blocking
 *     timeout has expired. Such tasks move from BLOCKED to READY. A task woken
 *     by a timeout is flagged so its blocking call returns a timeout status
 *     rather than success.
 *  3. Charges the tick to the running task's time slice (RTOS_TIME_SLICE).
 *     When the slice reaches zero it is reloaded, and if another READY task has
 *     the same priority the running task moves to the back of that priority's
 *     queue.
 *  4. Calls RTOS_TICK_HOOK, if defined, after the state above is updated.
 *  5. In RTOS_PREEMPTIVE mode, calls RTOS_port_request_switch() if a READY task
 *     now outranks the running task or the time slice expired. In RTOS_COOP
 *     mode it never requests a switch; woken tasks run at the next yield or
 *     blocking call.
 *
 * If the scheduler is locked (RTOS_scheduler_lock), steps 1 to 4 still happen
 * so no ticks are lost, but the switch request in step 5 is held back and
 * issued when the scheduler is unlocked.
 *
 * @par Context
 * Interrupt context only. Must be called at a fixed rate, which defines the
 * length of a tick. Missed or irregular calls make all delays and timeouts
 * drift.
 *
 * @par Timing
 * Runs in time proportional to the number of tasks woken on this tick, so keep
 * the tick rate and task count in line with your interrupt budget. It must not
 * block, allocate or call any RTOS API that can block.
 *
 * @par Nesting
 * Where other interrupts may call the _from_isr functions while the tick is
 * running, RTOS_tick protects the ready and delay lists with
 * RTOS_ENTER_CRITICAL / RTOS_EXIT_CRITICAL.
 *
 * @see RTOS_port_request_switch, RTOS_switch_context, RTOS_get_ticks
 */
static inline void RTOS_tick(void)
{
    RTOS_u32int require_switch = 0;
    RTOS_irq_state s = RTOS_ENTER_CRITICAL();

    // Step 1
    RTOS_interal_tick++;

    // Step 2
    for (RTOS_s32int x =0; x < RTOS_MAX_DELAY_LIST_CAPACITY; x++)
    {
        if (delay_arr[x] == NULL)
        {
            continue;
        }

        if ((delay_arr[x]->info->wake_tick - RTOS_interal_tick) <= 0)
        {
            task = delay_arr[x];
            task->info->task_state = RTOS_TASK_STATE_READY;
            // include task into highest priority
        }
    }

    // if time slice == 0
    // check through remaining list of tasks

    // Load heighest priority 

    // END of critical section
    RTOS_EXIT_CRITICAL();

    // Does User hoock exist
    #ifdef RTOS_USER_HOOK
    RTOS_USER_HOOK();
    #endif

    // If in Pre-Emptive
    #ifdef RTOS_PREEMPTIVE
    if (require_switch)
    {
        if (scheduler_locked) 
        {
            switch_pending = 1;
        }
        else
        {
            RTOS_port_request_switch();
        }
    }

}


#endif