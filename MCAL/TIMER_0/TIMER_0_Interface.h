#ifndef TIMER_0_INTERFACE_H
#define TIMER_0_INTERFACE_H

#include "../../SERVICES/STD_TYPES.h"
#include "../../SERVICES/BIT_MATH.h"
#include "TIMER_0_Config.h"
#include "TIMER_0_Private.h"

/* INTCON bits */
#define GIE_BIT    7
#define T0IE_BIT   5
#define T0IF_BIT   2

/* OPTION_REG bits */
#define T0CS_BIT   5    /* clock source: 0 = internal (timer mode) */
#define PSA_BIT    3    /* prescaler assignment: 0 = prescaler to Timer0 */
#define PS0_BIT    0    /* prescaler rate select bits PS0..PS2 */

/* Prescaler options (value written to PS0..PS2) */
#define TIMER0_PRESCALER_2     0
#define TIMER0_PRESCALER_4     1
#define TIMER0_PRESCALER_8     2
#define TIMER0_PRESCALER_16    3
#define TIMER0_PRESCALER_32    4
#define TIMER0_PRESCALER_64    5
#define TIMER0_PRESCALER_128   6
#define TIMER0_PRESCALER_256   7

void TIMER0_Init(void);
void TIMER0_Start(void);
void TIMER0_Stop(void);
void TIMER0_SetPreload(u8 PreloadValue);
void TIMER0_SetCallback(void (*Callback)(void));
void TIMER0_ISR(void);

#endif
