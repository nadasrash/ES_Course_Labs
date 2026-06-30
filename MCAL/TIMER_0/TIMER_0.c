#include "TIMER_0_Interface.h"

/* Holds the value reloaded into TMR0 after each overflow */
static u8 TIMER0_Preload = TIMER0_PRELOAD_DEFAULT;

void TIMER0_Init(void)
{
    /* Timer mode: clock from internal instruction cycle (T0CS = 0) */
    CLR_BIT(OPTION_REG, T0CS_BIT);

    /* Assign the prescaler to Timer0 (PSA = 0) */
    CLR_BIT(OPTION_REG, PSA_BIT);

    /* Set the prescaler rate (PS0..PS2) from config */
    OPTION_REG = (OPTION_REG & 0xF8) | (TIMER0_PRESCALER_SELECT & 0x07);

    /* Load the default preload value */
    TIMER0_Preload = TIMER0_PRELOAD_DEFAULT;
    TMR0 = TIMER0_Preload;

    /* Clear the overflow flag */
    CLR_BIT(INTCON, T0IF_BIT);
}

void TIMER0_Start(void)
{
    /* Clear flag, enable Timer0 interrupt and global interrupts */
    CLR_BIT(INTCON, T0IF_BIT);
    SET_BIT(INTCON, T0IE_BIT);
    SET_BIT(INTCON, GIE_BIT);
}

void TIMER0_Stop(void)
{
    /* Disable the Timer0 interrupt */
    CLR_BIT(INTCON, T0IE_BIT);
    CLR_BIT(INTCON, T0IF_BIT);
}

void TIMER0_SetPreload(u8 PreloadValue)
{
    TIMER0_Preload = PreloadValue;
    TMR0 = PreloadValue;
}

void (*TIMER0_Callback)(void) = 0;

void TIMER0_SetCallback(void (*ptr)(void))
{
    if (ptr != 0)
    {
        TIMER0_Callback = ptr;
    }
}

void TIMER0_ISR(void)
{
    /* Clear the overflow flag */
    CLR_BIT(INTCON, T0IF_BIT);

    /* Reload the preload value for a consistent period */
    TMR0 = TIMER0_Preload;

    /* Call the registered callback */
    if (TIMER0_Callback != 0)
    {
        TIMER0_Callback();
    }
}

