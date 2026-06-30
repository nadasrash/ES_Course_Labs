#include "../SERVICES/STD_TYPES.h"
#include "../SERVICES/BIT_MATH.h"
#include "../HAL/LED/LED_interface.h"
#include "../MCAL/GPIO/GPIO_interface.h"
#include "../MCAL/TIMER_0/TIMER_0_Interface.h"

#define LED_PORT   GPIO_PORTC
#define LED_PIN    GPIO_PIN0

/* Called every time Timer0 overflows - toggles the LED */
void Timer0_Tick(void)
{
    LED_Toggle(LED_PORT, LED_PIN);
}

int main(void)
{
    GPIO_Init();
    LED_Init(LED_PORT, LED_PIN);

    TIMER0_Init();
    TIMER0_SetCallback(Timer0_Tick);
    TIMER0_Start();

    while(1)
    {
        /* Timer0 interrupt toggles the LED in the background */
    }

    return 0;
}
