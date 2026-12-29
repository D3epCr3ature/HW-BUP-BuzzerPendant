
#include <avr/io.h>

// Note for later: TCA0 will be used for note duration
void TCA0_Init(void)
{
        /* Prescaler : Start timer with BIT0, then choose freq. divider */
        TCA0.SINGLE.CTRLA = CLKCTRL_PDIV_64X_gc;
        /* Split Mode: Disable split mode a.k.a. 2x8bits counters */
        TCA0.SINGLE.CTRLD = 0;

        /* Start timer with CTRLA[0] */
        //TCA0.CTRLA |= 1; 
}

// Note for later: TCB0 will drive the buzzer (PWM signal)
void TCB0_Init(void)
{
}

