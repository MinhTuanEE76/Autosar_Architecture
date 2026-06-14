#include "Port.h"
#include "Mcu.h"
#include "Dio.h"
#include "Can.h"
#include "stm32f407xxx_systick.h"


int main(void)
{
    /* Initialize the MCU */
    Mcu_Init(&Mcu_ConfigTable);
    Mcu_InitClock(MCU_CLOCK_168MHZ); /* Select clock setting 0 from the configuration table */
    Mcu_DistributePllClock();
    /* Initialize the Port driver with the configuration structure */
    Port_Init(&Port_ConfigTable);
    /* Initialize the SysTick timer */
    SYSTICK_Init(); /* Assuming a 16 MHz clock, this will generate a 1 ms tick */

    Can_Init(Can_ConfigSets);
    while(1)
    {
        Dio_FlipChannel(DIO_CHANNEL_ID(DIO_PORT_A,DIO_CHANNEL_7));

        SYSTICK_DelayMs(1000);      /* Delay 500ms */
    }

    return 0;
}
