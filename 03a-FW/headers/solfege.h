/* /!\ Automatically generated, edit at your own risk /!\\
 *
 * Header file with all basic notes (A0 -> C8, with in-between SHARPs)
 * Format: - A0
 *         - D3_SHARP
 *
 * Author: freqArr.py
 */

#ifndef   __SOLFEGE_H__
#define   __SOLFEGE_H__

#if defined(F_SOUND_TMR)

#define NO_NOTE   (0)

#define A0        ((F_SOUND_TMR)/(27.5))
#define A0_SHARP  ((F_SOUND_TMR)/(29.135))
#define B0        ((F_SOUND_TMR)/(30.868))

#define C1        ((F_SOUND_TMR)/(32.703))
#define C1_SHARP  ((F_SOUND_TMR)/(34.648))
#define D1        ((F_SOUND_TMR)/(36.708))
#define D1_SHARP  ((F_SOUND_TMR)/(38.891))
#define E1        ((F_SOUND_TMR)/(41.203))
#define F1        ((F_SOUND_TMR)/(43.654))
#define F1_SHARP  ((F_SOUND_TMR)/(46.249))
#define G1        ((F_SOUND_TMR)/(48.999))
#define G1_SHARP  ((F_SOUND_TMR)/(51.913))
#define A1        ((F_SOUND_TMR)/(55))
#define A1_SHARP  ((F_SOUND_TMR)/(58.27))
#define B1        ((F_SOUND_TMR)/(61.735))

#define C2        ((F_SOUND_TMR)/(65.406))
#define C2_SHARP  ((F_SOUND_TMR)/(69.296))
#define D2        ((F_SOUND_TMR)/(73.416))
#define D2_SHARP  ((F_SOUND_TMR)/(77.782))
#define E2        ((F_SOUND_TMR)/(82.407))
#define F2        ((F_SOUND_TMR)/(87.307))
#define F2_SHARP  ((F_SOUND_TMR)/(92.499))
#define G2        ((F_SOUND_TMR)/(97.999))
#define G2_SHARP  ((F_SOUND_TMR)/(103.83))
#define A2        ((F_SOUND_TMR)/(110))
#define A2_SHARP  ((F_SOUND_TMR)/(116.54))
#define B2        ((F_SOUND_TMR)/(123.47))

#define C3        ((F_SOUND_TMR)/(130.81))
#define C3_SHARP  ((F_SOUND_TMR)/(138.59))
#define D3        ((F_SOUND_TMR)/(146.83))
#define D3_SHARP  ((F_SOUND_TMR)/(155.56))
#define E3        ((F_SOUND_TMR)/(164.81))
#define F3        ((F_SOUND_TMR)/(174.61))
#define F3_SHARP  ((F_SOUND_TMR)/(185))
#define G3        ((F_SOUND_TMR)/(196))
#define G3_SHARP  ((F_SOUND_TMR)/(207.65))
#define A3        ((F_SOUND_TMR)/(220))
#define A3_SHARP  ((F_SOUND_TMR)/(233.08))
#define B3        ((F_SOUND_TMR)/(246.94))

#define C4        ((F_SOUND_TMR)/(261.63))
#define C4_SHARP  ((F_SOUND_TMR)/(277.18))
#define D4        ((F_SOUND_TMR)/(293.66))
#define D4_SHARP  ((F_SOUND_TMR)/(311.13))
#define E4        ((F_SOUND_TMR)/(329.63))
#define F4        ((F_SOUND_TMR)/(349.23))
#define F4_SHARP  ((F_SOUND_TMR)/(369.99))
#define G4        ((F_SOUND_TMR)/(392))
#define G4_SHARP  ((F_SOUND_TMR)/(415.3))
#define A4        ((F_SOUND_TMR)/(440))
#define A4_SHARP  ((F_SOUND_TMR)/(466.16))
#define B4        ((F_SOUND_TMR)/(493.88))

#define C5        ((F_SOUND_TMR)/(523.25))
#define C5_SHARP  ((F_SOUND_TMR)/(554.37))
#define D5        ((F_SOUND_TMR)/(587.33))
#define D5_SHARP  ((F_SOUND_TMR)/(622.25))
#define E5        ((F_SOUND_TMR)/(659.26))
#define F5        ((F_SOUND_TMR)/(698.46))
#define F5_SHARP  ((F_SOUND_TMR)/(739.99))
#define G5        ((F_SOUND_TMR)/(783.99))
#define G5_SHARP  ((F_SOUND_TMR)/(830.61))
#define A5        ((F_SOUND_TMR)/(880))
#define A5_SHARP  ((F_SOUND_TMR)/(932.33))
#define B5        ((F_SOUND_TMR)/(987.77))

#define C6        ((F_SOUND_TMR)/(1046.5))
#define C6_SHARP  ((F_SOUND_TMR)/(1108.7))
#define D6        ((F_SOUND_TMR)/(1174.7))
#define D6_SHARP  ((F_SOUND_TMR)/(1244.5))
#define E6        ((F_SOUND_TMR)/(1318.5))
#define F6        ((F_SOUND_TMR)/(1396.9))
#define F6_SHARP  ((F_SOUND_TMR)/(1480))
#define G6        ((F_SOUND_TMR)/(1568))
#define G6_SHARP  ((F_SOUND_TMR)/(1661.2))
#define A6        ((F_SOUND_TMR)/(1760))
#define A6_SHARP  ((F_SOUND_TMR)/(1864.7))
#define B6        ((F_SOUND_TMR)/(1975.5))

#define C7        ((F_SOUND_TMR)/(2093))
#define C7_SHARP  ((F_SOUND_TMR)/(2217.5))
#define D7        ((F_SOUND_TMR)/(2349.3))
#define D7_SHARP  ((F_SOUND_TMR)/(2489))
#define E7        ((F_SOUND_TMR)/(2637))
#define F7        ((F_SOUND_TMR)/(2793.8))
#define F7_SHARP  ((F_SOUND_TMR)/(2960))
#define G7        ((F_SOUND_TMR)/(3136))
#define G7_SHARP  ((F_SOUND_TMR)/(3322.4))
#define A7        ((F_SOUND_TMR)/(3520))
#define A7_SHARP  ((F_SOUND_TMR)/(3729.3))
#define B7        ((F_SOUND_TMR)/(3951.1))

#define C8        ((F_SOUND_TMR)/(4186))

#else /* not defined(F_SOUND_TMR) */

#error "F_SOUND_TMR not defined!"

#endif /* F_SOUND_TMR */

#endif /* __SOLFEGE_H__ */
