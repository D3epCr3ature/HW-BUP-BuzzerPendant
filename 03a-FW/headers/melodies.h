/*
 * Header file to store melodies/sequence of notes 
 */

#ifndef   __MELODIES_H__
#define   __MELODIES_H__

#if defined(F_SOUND_TMR)    && \
    defined(F_NOTE_LEN_TMR) && \
    defined(DIV_NOTE_LEN_TMR)

#include "solfege.h"

/*
 * Structure that represents a note and its duration
 * 
 * Note: The duration is given as a reload value
 *       for the timer that defines the note's duration.
 */
typedef struct {
        unsigned short note;
        unsigned short duration;
} timed_note;

/*
 * Define that convert a time in seconds (S) into a timer's reload value.
 */
#define NOTE_TIME(S)    ((S)*(F_NOTE_LEN_TMR/DIV_NOTE_LEN_TMR))

/*
 * Basic melody learned at school: Do-Re-Mi sequence
 */
volatile timed_note do_re_mi[] = {
        {14, 0}, /* Number of notes */

        {C4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {D4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {E4, NOTE_TIME(1./2)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/

        {D4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {E4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {F4, NOTE_TIME(1./2)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/

        {E4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {F4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {G4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {F4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {E4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {D4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {E4, NOTE_TIME(1./4)}, /*{NO_NOTE, NOTE_TIME(1./512)},*/
        {C4, NOTE_TIME(2.)}  , /*{NO_NOTE, NOTE_TIME(1./512)},*/
};

/*
 * 48 first seconds of the Grinch' song
 * /
volatile timed_note mean_one_mr_grinch[] = {
        {200+1, 0},                     /* Number of notes * /
        {NO_NOTE , NOTE_TIME(.5)},      /* Start up no note * /

        {C6_SHARP, NOTE_TIME(  2./ 21)},
        {D6      , NOTE_TIME( 16./ 77)},
        {NO_NOTE , NOTE_TIME(  8./ 77)},
        {C6_SHARP, NOTE_TIME(  3./ 77)},
        {NO_NOTE , NOTE_TIME(  5./ 33)},
        {C6      , NOTE_TIME(  3./ 77)},
        {NO_NOTE , NOTE_TIME( 13./ 77)},
        {A6_SHARP, NOTE_TIME( 26./ 77)},
        {NO_NOTE , NOTE_TIME( 13./231)},
        {G5      , NOTE_TIME(  8./ 77)},
        {NO_NOTE , NOTE_TIME(109./231)},
        {G5      , NOTE_TIME(  6./ 77)},
        {G5_SHARP, NOTE_TIME(  5./ 77)},
        {A6      , NOTE_TIME(  3./ 77)},
        {NO_NOTE , NOTE_TIME(  8./231)},
        {A6_SHARP, NOTE_TIME( 12./ 77)},
        {NO_NOTE , NOTE_TIME(  5./ 11)},
        {A6_SHARP, NOTE_TIME(  8./ 21)},
        {A6      , NOTE_TIME(  1./  7)},
        {NO_NOTE , NOTE_TIME( 10./ 21)},
        {F4_SHARP, NOTE_TIME(166./231)},
        {NO_NOTE , NOTE_TIME(  1./ 11)},
        {G4      , NOTE_TIME(  1./ 11)},
        {NO_NOTE , NOTE_TIME( 24./ 77)},
        {C5_SHARP, NOTE_TIME( 15./ 77)},
        {D5      , NOTE_TIME(  1./ 21)},
        {NO_NOTE , NOTE_TIME(  1./  7)},
        {C5_SHARP, NOTE_TIME(  3./ 77)},
        {NO_NOTE , NOTE_TIME(  5./ 33)},
        {C5      , NOTE_TIME(  3./ 77)},
        {NO_NOTE , NOTE_TIME( 12./ 77)},
        {A5_SHARP, NOTE_TIME( 85./231)},
        {NO_NOTE , NOTE_TIME(  1./ 33)},
        {G4      , NOTE_TIME(118./231)},
        {NO_NOTE , NOTE_TIME( 23./ 77)},
        {C5_SHARP, NOTE_TIME( 13./ 33)},
        {C5      , NOTE_TIME( 15./ 77)},
        {C5_SHARP, NOTE_TIME( 30./ 77)},
        {D5      , NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME( 37./ 77)},
        {D6      , NOTE_TIME( 20./231)},
        {NO_NOTE , NOTE_TIME(  1./  3)},
        {A5_SHARP, NOTE_TIME( 10./231)}, // You’re
        {NO_NOTE , NOTE_TIME(  5./ 33)},
        {C5      , NOTE_TIME(  3./ 77)}, // a
        {NO_NOTE , NOTE_TIME( 13./ 77)},
        {D5      , NOTE_TIME( 31./ 77)}, // mean
        {G4      , NOTE_TIME(  1./ 21)}, // one
        {NO_NOTE , NOTE_TIME(325./231)},
        {A5_SHARP, NOTE_TIME(  5./ 77)}, // Mis-
        {NO_NOTE , NOTE_TIME( 26./ 77)},
        {C5      , NOTE_TIME(  7./ 33)}, // -ster
        {C5_SHARP, NOTE_TIME(  1./ 11)}, // Grinch
        {NO_NOTE , NOTE_TIME(170./ 77)},
        {C4_SHARP, NOTE_TIME( 16./ 77)}, // You
        {D4      , NOTE_TIME( 81./ 77)}, // rea-
        {G3      , NOTE_TIME(  7./ 33)}, // -lly
        {E4      , NOTE_TIME(  1./  1)}, // are
        {NO_NOTE , NOTE_TIME(  1./ 21)},
        {A4      , NOTE_TIME( 16./ 77)}, // a
        {F4_SHARP, NOTE_TIME(  2./  7)}, // heel
        {NO_NOTE , NOTE_TIME( 27./ 77)},
        {D5_SHARP, NOTE_TIME( 17./ 77)},
        {NO_NOTE , NOTE_TIME( 46./231)},
        {D5      , NOTE_TIME(  8./ 77)},
        {NO_NOTE , NOTE_TIME(122./231)},
        {D6      , NOTE_TIME( 12./ 77)},
        {NO_NOTE , NOTE_TIME( 20./ 77)},
        {G4      , NOTE_TIME(  6./ 77)}, // You’re
        {NO_NOTE , NOTE_TIME( 10./ 77)},
        {A5      , NOTE_TIME(  6./ 77)}, // as
        {NO_NOTE , NOTE_TIME( 10./ 77)},
        {A5_SHARP, NOTE_TIME(  1./  7)}, // cu-
        {NO_NOTE , NOTE_TIME(  3./ 11)},
        {A5      , NOTE_TIME( 12./ 77)}, // -ddly
        {NO_NOTE , NOTE_TIME(  3./ 77)},
        {A5_SHARP, NOTE_TIME( 20./ 77)}, // as a
        {NO_NOTE , NOTE_TIME(  5./ 33)},
        {C5      , NOTE_TIME(  8./  77)}, // ca-
        {NO_NOTE , NOTE_TIME( 40./ 77)},
        {A5_SHARP, NOTE_TIME(  9./ 77)}, // -ctus
        {NO_NOTE , NOTE_TIME( 23./ 77)},
        {A5      , NOTE_TIME( 15./ 77)}, // and
        {A5_SHARP, NOTE_TIME(  7./ 33)}, // as
        {C5      , NOTE_TIME(  9./ 77)}, // char-
        {NO_NOTE , NOTE_TIME( 23./ 77)},
        {F4      , NOTE_TIME( 16./ 77)}, // -ming
        {C5      , NOTE_TIME( 16./ 77)}, // as
        {F4      , NOTE_TIME( 12./ 77)}, // an
        {NO_NOTE , NOTE_TIME( 10./231)},
        {D5      , NOTE_TIME( 12./ 77)}, // eel
        {NO_NOTE , NOTE_TIME( 51./ 77)},
        {A6_SHARP, NOTE_TIME(  3./ 77)}, // Mis-
        {NO_NOTE , NOTE_TIME( 30./ 77)},
        {A6      , NOTE_TIME(  4./ 77)}, // -ster
        {NO_NOTE , NOTE_TIME( 34./231)},
        {G5      , NOTE_TIME(  1./  1)}, // Gri-
        {NO_NOTE , NOTE_TIME( 62./231)},
        {G6      , NOTE_TIME( 12./ 77)}, // -nch
        {NO_NOTE , NOTE_TIME( 87./ 77)},
        {C4_SHARP, NOTE_TIME(  8./ 77)},
        {NO_NOTE , NOTE_TIME(  8./ 77)},
        {E5      , NOTE_TIME(  4./ 77)},
        {NO_NOTE , NOTE_TIME( 13./ 77)},
        {A5_SHARP, NOTE_TIME(  5./ 77)},
        {NO_NOTE , NOTE_TIME( 32./231)},
        {E5      , NOTE_TIME( 29./ 77)},
        {NO_NOTE , NOTE_TIME(  1./ 21)},
        {A5_SHARP, NOTE_TIME( 15./ 77)},
        {NO_NOTE , NOTE_TIME(  4./231)},
        {E5      , NOTE_TIME( 31./ 77)},
        {NO_NOTE , NOTE_TIME(  5./231)},
        {A5_SHARP, NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME(  2./ 21)},
        {E5      , NOTE_TIME( 16./ 77)},
        {A5_SHARP, NOTE_TIME( 26./ 77)},
        {NO_NOTE , NOTE_TIME(  1./ 11)},
        {D4_SHARP, NOTE_TIME( 32./ 77)},
        {NO_NOTE , NOTE_TIME(  4./ 77)},
        {D4      , NOTE_TIME( 46./ 77)},
        {NO_NOTE , NOTE_TIME( 10./ 33)},
        {F5_SHARP, NOTE_TIME( 32./ 77)}, // grea-
        {E5      , NOTE_TIME( 16./ 77)}, // -ssy
        {F5_SHARP, NOTE_TIME(  2./  7)}, // black
        {NO_NOTE , NOTE_TIME( 25./ 77)},
        {G5      , NOTE_TIME(  1./  7)}, // peel
        {NO_NOTE , NOTE_TIME(  3./ 11)},
        {D4      , NOTE_TIME( 37./ 77)},
        {NO_NOTE , NOTE_TIME(  1./  7)},
        {C4      , NOTE_TIME(  8./ 77)},
        {NO_NOTE , NOTE_TIME( 23./231)},
        {A4_SHARP, NOTE_TIME( 27./ 77)},
        {NO_NOTE , NOTE_TIME(  4./ 77)},
        {G3      , NOTE_TIME( 40./ 77)},
        {NO_NOTE , NOTE_TIME( 24./ 77)},
        {A4_SHARP, NOTE_TIME( 16./ 77)},
        {NO_NOTE , NOTE_TIME( 32./ 77)},
        {A4_SHARP, NOTE_TIME( 32./ 77)},
        {A4      , NOTE_TIME(  2./ 11)},
        {NO_NOTE , NOTE_TIME(101./231)},
        {F4_SHARP, NOTE_TIME( 59./ 77)},
        {NO_NOTE , NOTE_TIME(  5./ 77)},
        {G4      , NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME( 23./ 77)},
        {C5_SHARP, NOTE_TIME( 15./ 77)},
        {D5      , NOTE_TIME(  4./ 77)},
        {NO_NOTE , NOTE_TIME( 82./231)},
        {C5_SHARP, NOTE_TIME( 16./ 77)},
        {D5      , NOTE_TIME( 19./ 77)},
        {NO_NOTE , NOTE_TIME( 37./231)},
        {A5_SHARP, NOTE_TIME(  3./ 77)},
        {NO_NOTE , NOTE_TIME( 61./ 77)},
        {A5_SHARP, NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME(115./231)},
        {C5_SHARP, NOTE_TIME( 46./231)},
        {NO_NOTE , NOTE_TIME( 16./ 77)},
        {D5      , NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME(116./231)},
        {C4_SHARP, NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME(  6./ 77)},
        {C4      , NOTE_TIME( 20./ 77)},
        {NO_NOTE , NOTE_TIME( 12./ 77)},
        {A4_SHARP, NOTE_TIME(  1./  7)},
        {NO_NOTE , NOTE_TIME(  4./ 77)},
        {A4_SHARP, NOTE_TIME(  5./ 77)},
        {NO_NOTE , NOTE_TIME( 43./ 77)},
        {G3      , NOTE_TIME(  8./ 77)},
        {NO_NOTE , NOTE_TIME( 31./ 33)},
        {A5_SHARP, NOTE_TIME(  3./ 11)},
        {NO_NOTE , NOTE_TIME(  1./  7)},
        {A6_SHARP, NOTE_TIME(  8./ 77)},
        {NO_NOTE , NOTE_TIME( 23./231)},
        {G5      , NOTE_TIME(  6./ 77)},
        {NO_NOTE , NOTE_TIME( 10./ 77)},
        {A6_SHARP, NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME( 40./ 77)},
        {G4      , NOTE_TIME( 27./ 77)},
        {NO_NOTE , NOTE_TIME(  2./  7)},
        {F4_SHARP, NOTE_TIME( 12./ 77)},
        {NO_NOTE , NOTE_TIME( 10./ 21)},
        {F4_SHARP, NOTE_TIME(  9./ 77)},
        {NO_NOTE , NOTE_TIME( 16./ 77)},
        {C6      , NOTE_TIME( 12./ 77)}, // Your
        {NO_NOTE , NOTE_TIME( 12./ 77)},
        {D6      , NOTE_TIME(  2./  7)}, // heart’s
        {NO_NOTE , NOTE_TIME(  4./ 11)},
        {D4      , NOTE_TIME( 16./231)},
        {NO_NOTE , NOTE_TIME( 59./231)},
        {D6      , NOTE_TIME(  4./ 33)}, // an
        {NO_NOTE , NOTE_TIME( 43./231)},
        {E6      , NOTE_TIME( 24./ 77)}, // em-
        {NO_NOTE , NOTE_TIME( 74./231)},
        {E6      , NOTE_TIME( 83./231)}, // -pty
        {NO_NOTE , NOTE_TIME(  3./ 11)},
        {A7      , NOTE_TIME( 24./ 77)}, // hoo-
        {NO_NOTE , NOTE_TIME( 68./231)},
        {F6_SHARP, NOTE_TIME( 46./231)}, // -OOO-
        {NO_NOTE , NOTE_TIME( 94./231)},
        {D4      , NOTE_TIME( 37./231)}, // -le
        {NO_NOTE , NOTE_TIME( 64./ 77)},
};*/

#else /* not defined(F_SOUND_TMR)    ||
         not defined(F_NOTE_LEN_TMR) ||
         not defined(DIV_NOTE_LEN_TMR) */

#ifndef F_SOUND_TMR
#error "F_SOUND_TMR not defined!"
#endif

#ifndef F_NOTE_LEN_TMR
#error "F_NOTE_LEN_TMR not defined!"
#endif

#ifndef DIV_NOTE_LEN_TMR
#error "DIV_NOTE_LEN_TMR not defined!"
#endif

#endif

#endif /* __MELODIES_H__ */
