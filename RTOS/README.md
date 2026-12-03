# RTOS Architecture plan

# Rough architecture 
![alt text](rtos_blocks.png)

# Features


# Defaults
Defaults defined as 
``` c
#ifndef CONFIG_OPT
#define CONFIG_OPT default_value
#endif
```
with the overaching option for the user to have a predefined defaults file included by 
``` c
#ifdef USER_CONFIG
#include USER_CONFIG
#endif
```

# Types
All types should be self included and prefixed with module name 
```c
typedef unsigned char RTOS_u8
```

# Interface
STB style header where
``` c
#define RTOS_IMPLEMENTATIONS
#include "RTOS.h" 
```
is used to include the implementations otherwise its just the definitions

For the Port interface to deal with stack frames 
``` c
#ifdef RTOS_PORT_INTERFACE
    #include RTOS_PORT_INTERFACE
#elif defined(RTOS_PREEMPTIVE)
    #error "RTOS_PREEMPTIVE requires RTOS_PORT_INTERFACE (see Port Requirements)"
#endif
```


# Scheduling Type
User Can define what scheduling type is required by adding it to their config file by adding either 
``` c
#define RTOS_PREMPTIVE
#define RTOS_COOP
```
>[!NOTE]
>Default Value will be set if none is defined


# notes / findings

- stdatomic exists for builtin on a specific list of supported devices 
- Flags will need to self fix for COOPERATIVE if atomics are not supported / Error if PREEMTIVE is chosen

## TODO
- Define a structure for callbacks that need to be defined for the port access / store and load stack frames

