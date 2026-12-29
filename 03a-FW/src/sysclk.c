
#include "sysclk.h"

#include <avr/io.h>

/**
 * @note: From title 9.5.7.1 of Rev. A - 12/2019
 *        In order to write to registers protected by CCP,
 *        these steps are required:
 *        1. The software writes the signature that enables change of protected
 *           I/O registers to the CCP bit field in the CPU.CCP register.
 *        2. Within four instructions, the software must write
 *           the appropriate data to the protected register. */
int SysClock_Init(void) {
        /* Clock source   : Internal 16MHz */
        CCP = CCP_IOREG_gc;
        CLKCTRL.MCLKCTRLA = 0;
        /* Prescaler      : Enable it with BIT0, then choose divider
         *                  with remaining bits, starting at /2
         *                  Divider = 2 => F_CPU = 8MHz */
        CCP = CCP_IOREG_gc;
        CLKCTRL.MCLKCTRLB = CLKCTRL_PDIV_2X_gc /*| CLKCTRL_PEN_bm*/;
        /* Lock protection: Disable lock on clock regs */
        CCP = CCP_IOREG_gc;
        CLKCTRL.MCLKLOCK = 0;
        /* Is clock stable ? Check that choosen clock is stable */
        /*if ( ! (CLKCTRL.MCLKSTATUS & CLKCTRL_OSC20MS_bp) ) {
                return 0;
        }*/
        /* Force run clock (16MHz)        : Avoid waiting for oscillator's 
         *                                  start-up on wake up.
         *                                  Disabled */
        CCP = CCP_IOREG_gc;
        CLKCTRL.OSC20MCTRLA = 0x00;
        /* Clock fine tuning (16MHz)      : Sef-explanatory, if untouched
         *                                  loaded values are based off
         *                                  FUSE.OSCCFG */
        //CCP = CCP_IOREG_gc;
        //CLKCTRL.OSC20MCALIBA = 0xFF;
        /* Osci. temp. fine tuning (16MHz): Same as above, but with temp. */
        //CLKCTRL.OSC20MCALIBB = 0x05;
        /* Force run clock (32kHz)        : Avoid waiting for oscillator's
         *                                  start-up on wake up.
         *                                  Disabled */
        CCP = CCP_IOREG_gc;
        CLKCTRL.OSC32KCTRLA = 0;
        return 1;
}

