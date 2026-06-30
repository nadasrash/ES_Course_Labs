#ifndef TIMER_0_PRIVATE_H
#define TIMER_0_PRIVATE_H

#include "../../SERVICES/STD_TYPES.h"

/* Timer0 counter register */
#define TMR0    (*((volatile u8*)0x101))

/* Shared registers - guarded so they don't clash with EXT_INT */
#ifndef OPTION_REG
#define OPTION_REG  (*((volatile u8*)0x181))
#endif

#ifndef INTCON
#define INTCON      (*((volatile u8*)0x18B))
#endif

#endif
