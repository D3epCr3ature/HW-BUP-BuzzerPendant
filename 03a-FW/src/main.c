
#include <stdlib.h>
#include <avr/interrupt.h>

#include "sysclk.h"
#include "timer.h"
#include "gpio.h"

#define F_SOUND_TMR             1000000 /* [Hz] */
#define F_NOTE_LEN_TMR          1000000 /* [Hz] */
#define DIV_NOTE_LEN_TMR             64 /* [Hz] */
#include "melodies.h"

int main(void) {

        SysClock_Init();
        //timerA_Init();
        //timerB_Init();
        //gpios_Init();

        while (1) {  }

        return EXIT_SUCCESS;
}

/* SW interrupt: Actions control */

/* Timer interrupt: Waveform output for the buzzer'sound */

/* Timer interrupt: Buzzer's note duration */
void __attribute__ ((__signal__,__INTR_ATTRS)) TCB0_INT_vect (void) {
//ISR(TCB0_INT_vect) {
}

