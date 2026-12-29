#!/usr/bin/python
# Small script to generate a C header file for each note.
# Use note frequencies and the timer's frequency
# to create the defines:
# #define A0        ((PWM_TMR_FREQ)/(27.5))
#
# Doing so allows to compute directly the reload value for the used timer.
#
# Author: D3epCr3ature
#

from math    import floor
from pathlib import Path

# Number of timer iteration: MS/MS_TMR
#                          = (1/FREQ)/(1/FREQ_TMR)
#                          = FREQ_TMR/FREQ

# Global that allow to output the string either through STDOUT or into a file
write_in_file       = True
# Guard directive name
guard_directive = "__SOLFEGE_H__"
# Global to define the timer frequency's define
tmr_freq_define_name = "F_SOUND_TMR"

# Function that determine whether the output is in STDOUT or a file
def print_fn(f, string):
        if write_in_file:
                f.write(string)
        else:
                print(string, end='')

# Function to stringify the note and its octave
def stringify_note(note, octave):
        tmp = list(note)           # Transform the note into a list
        tmp.insert(1, str(octave)) # Add the octave after the note (pos @ 1)
        return "".join(tmp)        # Transform the list into a singular string

### MAIN FN ###
def main(args=None) -> str:
        #NOTE_NAMES = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B']
        NOTE_NAMES = ['C', 'C_SHARP', 'D', 'D_SHARP', 'E', 'F', 'F_SHARP', \
                      'G', 'G_SHARP', 'A', 'A_SHARP', 'B']
        frequencies = [440.0 * (2 ** ((midi - 69) / 12)) for midi \
                                                         in range(21, 109)]
        f = None
        if write_in_file:
                filename = "solfege.h"
                if Path(filename).exists():
                        f = open(filename, 'w')
                else:
                        f = open(filename, 'x')

        # File introduction
        print_fn(f, '/* /!\\ Automatically generated, ' \
                    'edit at your own risk /!\\\\\n *\n')
        print_fn(f, ' * Header file with all basic notes (A0 -> C8, ' \
                    'with in-between SHARPs)\n')
        print_fn(f, ' * Format: - A0\n')
        print_fn(f, ' *         - D3_SHARP\n *\n')
        print_fn(f, ' * Author: freqArr.py\n */\n\n')

        # Guard directive
        print_fn(f, '#ifndef   %s\n' % guard_directive)
        print_fn(f, '#define   %s\n\n' % guard_directive)

        # #ifdef directive
        print_fn(f, '#if defined(%s)\n\n' % tmr_freq_define_name)

        # NO_NOTE entry
        print_fn(f, '#define %-*s (0)\n\n' % (len(NOTE_NAMES[1])+2, "NO_NOTE"))

        #for i in range(0, len(frequencies)):
        #    octave = floor(i / len(NOTE_NAMES))
        #    print(f'octave: {octave}')
        # First 3 entries in octave '0'
        for i, note in enumerate(NOTE_NAMES[-3:]):
                built_note = stringify_note(note, 0)
                print_fn(f, '#define %-*s ((%s)/(%.5g))\n' %   \
                            (len(NOTE_NAMES[1])+2, built_note, \
                             tmr_freq_define_name, frequencies[i]))
        print_fn(f, '\n')

        # All octave that have the note's full range
        for i in range(0, len(frequencies) // len(NOTE_NAMES)):
                k = i * len(NOTE_NAMES) + 3
                for j, note in enumerate(NOTE_NAMES):
                        built_note = stringify_note(note, i+1)
                        print_fn(f, '#define %-*s ((%s)/(%.5g))\n' %   \
                                    (len(NOTE_NAMES[1])+2, built_note, \
                                     tmr_freq_define_name, frequencies[k+j]))
                print_fn(f, '\n')

        # Last entry in octave '8'
        built_note = stringify_note('C', 8)
        print_fn(f, '#define %-*s ((%s)/(%.5g))\n' %   \
                    (len(NOTE_NAMES[1])+2, built_note, \
                     tmr_freq_define_name, frequencies[-1]))

        print_fn(f, '\n#else /* not defined(%s) */\n' % tmr_freq_define_name)
        print_fn(f, '\n#error "%s not defined!"\n' % tmr_freq_define_name)
        print_fn(f, '\n#endif /* %s */\n' % tmr_freq_define_name)

        print_fn(f, '\n#endif /* %s */\n' % guard_directive)
        if write_in_file:
                f.close()

        return

### ACTUAL MAIN ###
if __name__ == "__main__":
        main()

