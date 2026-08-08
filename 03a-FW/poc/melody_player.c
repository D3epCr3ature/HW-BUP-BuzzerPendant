/*..-------------------------------------------------------------------------.
../ .-----------------------------------------------------------------------. \
./´/
|x| __--""'\
|x|  ,__  -'""`;
|x| /   \  /"'  \
|x|   __// \-"-_/
|x| ´"   \  |           > Title : melody_player (main)
|x| \     |  \  _.-"',
|x| "^,-´\/\  '" ,--. \     > Author: D3epCr3ature
|x|  \|\| | | , /    | |
|x|     '`'\|._ |   / /     > Description
|x|         '\),/  / |          > Proof-of-Concept (PoC) with an MSP430F5529 DK
|x|           |/.-"_/
|x| .__---+-_/'|--"         > Behavior: SW1 - Increase and loop melody idx
|x|         _| |_--,                    SW2 - Play/Pause melody
|x|        ',/ |   /                    Toupad LEDs - Show melody's idx
|x|        /|| |  /                     TA0 - Control note's duration
|x|     |\| |/ |- |                     TA2 - Control buzzer's PWM <=> note
|x| .-,-/ | /  '/-"
|x| -\|/-/\/ ^,'|
|x| _-     |  |/
|x|  .  --"  /
|x| /--__,.-/
.\`\________________________________________________________________________/´/
..`__________________________________________________________________________´
==============================================================================>
=============================================================================*/
/* TODO: Add debounce mechanism (FYI: Final project will have 1 switch
 *                                    and 2 timers)
 *       1st idea: As timing can be accumulate through note durations
 *                 Define some states, such as PLAYING/NOT PLAYING
 *                 NOT PLAYING -> PLAYING: Use note's duration to avoid
 *                                         state's update before X[s]/[ms]
 *                 PLAYING -> NOT PLAYING: Stops both timers and use 1 of them
 *                                         as time counting
 *                 Alongside that approch, define a PBTN structure
 *                 with states, like: Ready, Debounce, waitEndDebounce
 *                 (2 states might be enough) */
#include <msp430f5529.h>

#define PWM_TMR_FREQ            1000000
#define DURATION_TMR_FREQ       1000000
#define DURATION_TMR_DIV             64
#include "solfege.h"
#include "melodies.h"

// Switch 1 : S1 on P1.7
#define SW1_PIN         P1IN
#define SW1_BIT         BIT7
#define SW1_POS            7
// Switch 2 : S2 on P2.2
#define SW2_PIN         P2IN
#define SW2_BIT         BIT2
#define SW2_POS            2

/// Touchpad LEDs : Square -> Circle
// LED 4    : LED4 on P1.1
#define LED4_POS           1
// LED X    : LEDX on P1.(X-3)
// LED 8    : LED8 on P1.5
#define TPAD_LEDS_POUT  P1OUT
#define TPAD_LEDS_BITS  (BIT1 | BIT2 | BIT3 | BIT4 | BIT5)

/* Array of pointers on timed_note <=> Array of melodies */
timed_note * const melodies[] = {
        do_re_mi,
        mean_one_mr_grinch,
};

/* Globals .. */
/* .. to choose which melody is currently selected */
int melody_idx    = 0;
/* .. to get the melody's length, without derefering the array multiple times */
int melody_length = 0;
/* .. to choose which note is currently played 
 * Note: Start at 1, because the first note in a melody is the length of it */
int note_idx   = 1;
/* .. to determine the status of the system:
 *     - 0-No melody is playing
 *     - 1-A melody is playing */
int is_playing = 0;

void GPIO_Init(void)
{
        /* - P1.1->5 as LEDs output
         * - P1.7    as switch input with Pull-UP resistor */
        P1SEL  = 0;
        P1DIR  = ~SW1_BIT;
        P1REN |=  SW1_BIT;
        /* LED display the melody's index currently selected */
        P1OUT  =  (SW1_BIT | 1 << (1+melody_idx));
        P1IES |=  SW1_BIT; // Edge selection: Falling
        P1IE  |=  SW1_BIT; // Enable interrupt

        /* - P2.2    as switch input with Pull-UP resistor
         * - P2.4    set special output fn -> Output capture of TA2 (TA2.1) */
	P2SEL  =  BIT4;
	P2DIR  =  BIT4;
        P2REN |=  SW2_BIT;
        P2OUT |=  SW2_BIT;
        P2IES |=  SW2_BIT; // Edge selection: Falling
        P2IE  |=  SW2_BIT; // Enable interrupt
}

// Timer A0 used for note duration
void TA0_Init(void)
{
        TA0CCR0  = 0;           // Period     register
        TA0CCR1  = 0;           // Duty-cycle register (50% = PWM_PERIOD/2)
        TA0CCTL1 = OUTMOD_7;    // MODE 7: Reset/Set high

        /* Timer control set to:
         * - SMCLK @ 1MHz
         * - Divider /64 to enable 4sec note
         *   - ID_3     -> /8 \_,-> /64
         *   - TAIDEX_7 -> /8 /
         * - Enable interrupt
         * - Mode to use: Up (MC_1)
         * Note: MC_0 -> MC not set => Timer Off/Stopped */
        TA0CTL  = TASSEL_2 | ID_3 | TAIE;
        TA0EX0  = TAIDEX_7;
}

// Timer A2 used to drive buzzer (PWM signal) over P2.4
void TA2_Init(void)
{
        TA2CCR0  = 0;           // Period     register
        TA2CCR1  = 0;           // Duty-cycle register (50% = PWM_PERIOD/2)
        TA2CCTL1 = OUTMOD_7;    // MODE 7: Reset/Set high

        /* Timer control set to:
         * - SMCLK @ 1MHz
         * - Without divider -> /1
         * - Mode to use: Up (MC_1)
         * Note: MC_0/MC not set => Timer Off */
        TA2CTL  = TASSEL_2 | ID_0;
}

int main(void)
{
        /* Disable watchdog */
        WDTCTL = WDTPW | WDTHOLD;

        GPIO_Init();
        TA2_Init();
        TA0_Init();

        /* Enter Low power mode 0, with interrupt enabled */
        _bis_SR_register(LPM0_bits | GIE);

        while (1) /* TODO: Trigger melody from switch */ ;

        return 0;
}

// TODO: Only one button, like necklace pendant's goal
void __attribute__((__interrupt__(PORT1_VECTOR))) next_pbtn_isr(void)
{
        if (is_playing) {
                /* Do nothing wait until song end to choose a new one. */

                /* Manually clear interrupt flag */
                P1IFG &= ~SW1_BIT;
                return;
        }

        melody_idx++;
        if (melody_idx >= (sizeof(melodies)/sizeof(*melodies)))
                melody_idx = 0;

        /* DBG: 5 Bits melody index on Touchpad LEDs (+1 to avoid showing 0) */
        TPAD_LEDS_POUT &= ~TPAD_LEDS_BITS;
        TPAD_LEDS_POUT |= ((melody_idx+1) << LED4_POS);

        /* Manually clear interrupt flag */
        P1IFG &= ~SW1_BIT;
}

/* TODO: In order to lighten ISR, transform the system into a SM... */
void __attribute__((__interrupt__(PORT2_VECTOR))) play_pbtn_isr(void)
{
        static unsigned short new_note     = 0;
        static unsigned short new_duration = 0;

        if (is_playing) {
                /* Stop timers */
                TA0CTL &= ~MC_3;
                TA2CTL &= ~MC_3;

                /* Stop currently playing melody */
                is_playing = 0;

                /* Manually clear interrupt flag */
                P2IFG &= ~SW2_BIT;
                return;
        }
        is_playing = 1;

        /* Reset note index to first note and recover values */
        note_idx = 1;
        melody_length = melodies[melody_idx]->note;
        new_note      = melodies[melody_idx][note_idx].note;
        new_duration  = melodies[melody_idx][note_idx].duration;

        /* Update note */
        TA2CCR1  = new_note/2;
        TA2CCR0  = new_note;

        /* Update duration */
        TA0CCR1  = new_duration/2;
        TA0CCR0  = new_duration;

        /* Start timers */
        TA2CTL |= MC_1;
        TA0CTL |= MC_1;

        /* Manually clear interrupt flag */
        P2IFG &= ~SW2_BIT;
}

void __attribute__((__interrupt__(TIMER0_A1_VECTOR))) tmr_on_melody_length_isr(void)
{
        static unsigned short new_note     = 0;
        static unsigned short new_duration = 0;

        /* DBG: LED1 for timing control */
        //P1OUT ^= (BIT0);

        note_idx++;

        /* DBG: 5 Bits note index on Touchpad LEDs */
        //TPAD_LEDS_POUT &= ~TPAD_LEDS_BITS;
        //TPAD_LEDS_POUT |= (note_idx << LED4_POS);

        /* Stop timers and play when melody ends */
        if (note_idx > melody_length) {
                TA0CTL &= ~MC_3;
                TA2CTL &= ~MC_3;

                is_playing = 0;
                TA0CTL &= ~TAIFG; // Clear interrupt flag
        }

        new_note     = melodies[melody_idx][note_idx].note;
        new_duration = melodies[melody_idx][note_idx].duration;

        /* Update note */
        TA2CCR1  = new_note/2;
        TA2CCR0  = new_note;

        /* Update duration */
        TA0CCR1  = new_duration/2;
        TA0CCR0  = new_duration;

        TA0CTL &= ~TAIFG; // Clear interrupt flag
}

