/**
 * @file RTOS_INTERFACE_TEMPLATE.h
 * @author Ben Marples
 */

// Port types (port must define) ---------------------------------
// RTOS_registers        saved register set
// RTOS_stack_frame      layout of a saved task context
// RTOS_port_stack_t     stack element type (e.g. RTOS_u32int)
// RTOS_PORT_STACK_GROWS_DOWN   1 or 0
// RTOS_PORT_STACK_ALIGN        bytes (e.g. 8 for ARM AAPCS)

// Required Function implementations -----------------------------
// (needed in BOTH modes)

// Build the initial frame so the first "restore" of this task jumps
// into Task(params). Also set up a return path to RTOS_task_exit.
void RTOS_port_task_init_stack(RTOS_Task *task,
                               void (*entry)(void *),
                               void *params,
                               RTOS_port_stack_t *stack_base,
                               RTOS_u32int stack_size);

// Save current context into 'from', load 'to'. Hand-written asm
// in most ports. Must be the ONLY place registers are touched.
void RTOS_port_switch_context(RTOS_Task *from, RTOS_Task *to);

// Load the first task and never return (scheduler start).
void RTOS_port_start_first_task(RTOS_Task *first);

// Critical sections (disable/restore interrupts, must nest)
#define RTOS_ENTER_CRITICAL() /* save irq state + disable */
#define RTOS_EXIT_CRITICAL()  /* restore saved irq state  */

// COOP ----------------------------------------------------------
// Nothing extra beyond the above. RTOS_task_yield() and blocking
// calls call RTOS_port_switch_context() directly, in task context.
// Optional:
void RTOS_port_idle(void); // e.g. WFI / hlt when nothing is READY

// PRE-EMPTIVE ---------------------------------------------------
// Ask for a switch to happen at the lowest-priority interrupt
// (PendSV on Cortex-M, software interrupt on others). The handler
// it triggers calls RTOS_switch_context(), so the tick ISR itself
// never switches.
void RTOS_port_request_switch(void);

// True if running in interrupt context (guards _from_isr APIs
// and stops blocking calls being made from an ISR).
RTOS_u8int RTOS_port_in_isr(void);

// Atomics (or critical-section fallback): load, store, add, cas
// on RTOS_u32int. Needed for the scheduler lock flag, tick counter
// and pending-switch flag. If unavailable, RTOS_PREEMPTIVE should
// #error, as per your notes.