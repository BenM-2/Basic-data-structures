# RTOS Architecture plan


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

# Scheduling Type
User Can define what scheduling type is required by adding it to their config file by adding either 
``` c
#define RTOS_PREMPTIVE
#define RTOS_COOP
```