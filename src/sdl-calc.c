/*
 * sdl-calc.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2026 - MT
 *
 * Emulation of various models of HP calculator for using SDL.
 * 
 * Development forked from x11-calc.
 *
 * Deliberately  does not use 'getopt' or 'argparse' to parse command  line
 * in  order  to minimize the number of dependencies and make it easier  to
 * build the code on as many different systems as possible.
 *
 * This  program is free software: you can redistribute it and/or modify it
 * under  the terms of the GNU General Public License as published  by  the
 * Free  Software Foundation, either version 3 of the License, or (at  your
 * option) any later version.
 *
 * This  program  is distributed in the hope that it will  be  useful,  but
 * WITHOUT   ANY   WARRANTY;   without even   the   implied   warranty   of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
 * Public License for more details.
 *
 * You  should have received a copy of the GNU General Public License along
 * with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * 13 Jun 13   0.1   - Initial version - MT
 * 16 Jun 13         - Can use predefined button colours - MT
 *                   - Added text to buttons - MT
 *                   - Defined all font names and colours as constants - MT
 * 17 Jun 13         - All fonts now loaded in main routine - MT
 * 18 Jun 13         - Added font attributes to each button - MT
 * 23 Jun 13         - Added  button_create to create a button and return a
 *                     pointer to the new structure - MT
 *                   - Changed button_draw now extracts parameters from the
 *                     button structure - MT
 *                   - Modified  string  constants  in  key  definitions to
 *                     define any hex character codes properly - MT
 * 27 Jun 13         - Any error opening the display are now handled in the
 *                     same way as other errors - MT
 * 30 Jun 13         - Defined text colours as constants - MT
 * 01 Jul 13         - Buttons now move when pressed - MT
 * 02 Jul 13         - Separated  code  and  headers for button and  colour
 *                     manipulation into separate files - MT
 * 07 Jul 13         - Made  all global variables local  variables  (except
 *                     fonts) - MT
 *                   - Use window size hints to set window size - MT
 *                   - Changed  display  of inverse trig functions so  that
 *                     minus sign is shown as a super script - MT
 * 14 Jul 13         - Added display segments - MT
 * 15 Jul 13         - Created a display , to allow the 7 segment LEDs
 *                     to  be  handled as a single display entity  to  make
 *                     updating the display easier - MT
 * 14 Aug 13         - Tidied up comments - MT
 * 17 Aug 13         - Window is now redrawn automatically when application
 *                     loads - MT
 * 09 Mar 14         - Created separate files for code that is dependent on
 *                     calculator the model - MT
 * 10 Mar 14         - Changed key code indexes to BCD hex values - MT
 *                   - Changed  names  of display masks to highlight  their
 *                     association with the display module - MT
 * 07 Dec 18         - Finally remembered how to pass WM_DELETE messages to
 *                     the  message loop so the application exits  properly
 *                     when the user closes the application window - MT
 *                   - When a key is 'pressed' the display goes blank for a
 *                     brief interval (just like the real thing) - MT
 * 10 Dec 18         - Alternate  function key now LIGHT_BLUE, allowing  it
 *                     to be a different colour to the alternate text - MT
 * 11 Dec 18         - Tidied up comments again - MT
 * 23 Aug 20         - Modified the debug code (again), optional debug code
 *                     executed using the debug() macro, with print() being
 *                     used to print diagnostic messages - MT
 * 30 Aug 20         - Added number formatting routines - MT
 * 31 Aug 20         - Made  version(), about(), and error() model specific
 *                     so that the name reflects the model number - MT
 * 31 Aug 20         - Resolved dependencies between header files by moving
 *                     common function definitions to a separate file - MT
 * 08 Aug 21         - Tidied up spelling errors in the comments - MT
 * 09 Aug 21         - The main program loop now checks for pending  events
 *                     before  processing  any event messages, so NextEvent
 *                     no longer blocks program execution - MT
 * 10 Aug 21         - Moved  version(), about(), and error() back to their
 *                     original position - MT
 * 16 Aug 21         - Executes a single instruction in every iteration  of
 *                     the main event loop - MT
 * 19 Aug 21         - Modified processor simulation to make it more object
 *                     orientated - MT
 * 21 Aug 21         - Removed short form of the help option and fixed help
 *                     text - MT
 *                   - Added a flags for the Shift, Ctrl and Alt keys - MT
 *                   - Added single step and trace command line options and
 *                     the ability  to control the processor  using  ctrl-s
 *                     and ctrl-q for single stepping, and ctrl-t to enable
 *                     or disable tracing - MT
 *                   - Added definition for commit id - MT
 * 30 Aug 21         - Separated version and licence notices into their own
 *                     routines - MT
 *                   - Abort if an error occurs - MT
 *  2 Sep 21         - Can  now  enable single stepping and tracing using a
 *                     hard-coded break-point - MT
 *  5 Sep 21         - The display is no longer blanked automatically  when
 *                     a key is pressed - MT
 *                   - Key press events now handled properly using keypress
 *                     and keystate properties - MT
 *                   - Tidied up comments - MT
 *  9 Sep 21         - Don't trace busy loops - MT
 * 12 Sep 21         - Fixed bug with single step and trace  - MT
 *                   - Added option to allow break-point to be set from the
 *                     command line - MT
 * 14 Sep 21         - Eliminated  the delay between ticks when the display
 *                     is blank - MT
 *             0.2   - HP21 simulator works !!
 * 15 Sep 21         - The  escape key now resets the simulator instead  of
 *                     exiting - MT
 * 16 Sep 21         - Improved the display flicker problem by updating the
 *                     display  only once every 100 ticks instead  of every
 *                     tick- MT
 * 18 Sep 21         - Added keycode to the button properties and a  method
 *                     to  determine if this corresponds to a  button which
 *                     allows a button to be operated by a key - MT
 * 19 Sep 21         - Created  a keyboard class to keep track of the input
 *                     state and translate keystrokes into characters - MT
 * 21 Sep 21         - Set the default active button to NULL - MT
 * 28 Sep 21         - The  escape key now mapped to 'Clx' - MT
 *  1 Oct 21         - Converted flags to Boolean variables - MT
 *  2 Oct 21         - Changed property names - MT
 *  4 Oct 21         - Added the ability to display the CPU registers using
 *                     Ctrl-R when in trace mode - MT
 *  7 Oct 21   0.3   - HP25 simulator now working..
 * 10 Oct 21         - Allows  switches  and buttons to be undefined if not
 *                     used - MT
 * 11 Oct 21         - Most text  messages are now defined in  the  header,
 *                     this allows the content to be defined separately for
 *                     each platform which means that about() and licence()
 *                     can  be replaced by simple calls to fprintf().  This
 *                     also  makes it easier to support multiple  languages
 *                     if necessary in the future  - MT
 *                   - Required  colour depth now defined in header (allows
 *                     code to work on VMS using a black and white  display
 *                     without being modified) - MT
 * 12 Oct 21         - Added routine to display warnings - MT
 * 14 Oct 21         - Added support for continuous memory - MT
 * 16 Oct 21   0.4   - HP29 simulator works..!
 *                   - Undefined  switches should be off.  Rather strangely
 *                     the HP27 tests S3 even though it doesn't have a mode
 *                     select switch - go figure - MT
 *             0.5   - HP27 simulator works (requires testing).
 *             0.6   - HP31 and HP32 simulators work (require testing).
 * 26 Oct 21   0.7   - Added the ability to allow the user to specify which
 *                     file should be used when restoring the initial state
 *                     of  the registers on the command line (only  applies
 *                     to models with continuous memory) - MT
 *                   - HP 33C simulator works.
 * 29 Oct 21         - Draw display when window is exposed - MT
 * 01 Nov 21         - Explicitly define the cursor - MT
 *                   - Attempts to center the window on the  display.  Most
 *                     window managers ignore this, but it does work if the
 *                     application is invoked directly by startx - MT
 * 02 Nov 21         - Allows size of the window to be changed by modifying
 *                     the value of SCALE at compile time - MT
 * 15 Nov 21         - Holding down the off switch for two seconds will end
 *                     the simulation - MT
 * 17 Nov 21         - Defined text messages as string constants instead of
 *                     macros and moved them into this file to get the code
 *                     to compile using VAXC.  I would have preferred to be
 *                     able  to define them in a separate language specific
 *                     module but I can't figure out how to make it work on
 *                     the older C compilers - MT
 * 21 Nov 21         - Mapped backspace key to escape - MT
 * 28 Nov 21         - Made the trace flag a processor property - MT
 *             0.8   - HP34 simulator works (require testing).
 * 02 Dec 21         - Removed any references to TRACE and fixed the bug in
 *                     the CPU status that broke radians on the HP29 - MT
 * 07 Dec 21         - Fixed bug in trace - MT
 * 16 Dec 21         - Since later models use more complex tests to monitor
 *                     user input detecting and suppressing the output from
 *                     a 'busy wait' loop isn't useful so I removed it - MT
 * 17 Dec 21         - Counts number of ticks elapsed when holding down the
 *                     off switch instead of counting the number of seconds
 *                     which is more accurate and removes the dependency on
 *                     time.h - MT
 * 20 Dec 21         - Changed all #ifdef to #if defined() - MT
 * 22 Dec 21         - Uses model numbers for conditional compilation - MT
 * 26 Dec 21         - Checks the on/off switch state at startup - MT
 * 03 Jan 22         - Added ability to trap execution of an opcode - MT
 * 03 Jan 22         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 04 Jan 22         - Updated help text - MT
 * 12 Jan 22         - Only sets mode switch state at start up - MT
 *                   - Checks  for breakpoints and instruction traps at the
 *                     same time - MT
 * 21 Jan 22   0.9   - Moved text messages to a separate file  - MT
 * 23 Jan 22         - Removed unwanted debug code - MT
 * 29 Jan 22         - Added an optional bezel to the display, not that you
 *                     will see it yet - MT
 * 31 Jan 22         - Added support for the HP10C, HP11C, HP12C, HP15C and
 *                     HP16C - MT
 * 28 Feb 22         - Read option implemented to allow ROM contents to  be
 *                     loaded from a file - MT
 * 04 Mar 22         - Modified  the delay between each tick for the HP10C,
 *                     HP11C, HP12C, HP15C and HP16C - MT
 * 14 Mar 22         - Modified delay timings to speed up the HP10C, HP11C,
 *                     HP12C, HP15C and HP16C slightly.
 * 31 Mar 22         - Modified way the delay values are calculated to make
 *                     the time needed to hold down the off button the same
 *                     for all simulators - MT
 *                   - Reduced the length of time that the off button  must
 *                     be held down to exit - MT
 * 26 May 22         - Blank line after an error message not needed - MT
 * 11 Dec 22         - Renamed models with continious memory and added HP25
 *                     HP33E and HP38E - MT
 * 24 Dec 22         - Command line parsing routine now uses the same macro
 *                     definitions as the the error message definitions.
 *                   - Execution  speed  now uses VOYAGER and  SPICE  macro
 *                     definitions - MT
 * 28 Dec 22         - Changed the name of printer mode status from mode to
 *                     print - MT
 *                   - Changed the name of prgm/run mode status from select
 *                     to mode - MT
 * 18 Jan 23         - Fixed  warnings when adding an offset to the pointer
 *                     to a string (__DATE__ + 9 and __DATE__ +7) - MT
 * 02 Feb 23         - Changed 'linux' to '__linux__' to fix a problem with
 *                     conditional compilation that stopped keypress events
 *                     from being processed - MT
 * 15 Oct 23         - Checks  the window size and resizes it if  necessary
 *                     if the Windows Manager doesn't act on  WM_SIZE_HINTS
 *                     (WSL2, Raspberry Pi OS) - MT
 * 16 Oct 23         - Decided not to include any code to work around a bug
 *                     in the Wayfire Window Manager that means it does not
 *                     respond properly to WM_SIZE_HINTS, hopefully it will
 *                     be fixed upsteam - MT
 * 21 Oct 23   0.10  - HP10 now uses a three positon switch to select print
 *                     mode - MT
 * 22 Oct 23         - Switch state now updated via a method - MT
 * 26 Oct 23         - Make the HP10 disable the display in PRINT mode - MT
 * 01 Nov 23         - Added /ROM qualifier for non Unix like plaforms - MT
 * 10 Feb 24         - Check that the ROM contents are not empty, and print
 *                     an error if they are.  Hopefully this will serve  as
 *                     a reminder to specify the ROM file when using any of
 *                     the Voyager emulators - MT
 *                   - Use  ROM_SIZE instead of calculating the size of the
 *                     ROM - MT
 *             0.11  - Display the version information just before the  ROM
 *                     size when starting so any error messages are printed
 *                     before the version number is shown - MT
 * 18 Feb 24         - Updated  version number format to include the  build
 *                     number - MT
 * 19 Feb 24         - Check that stat() was successful before checking the
 *                     if the file is a directory or a file! - MT
 *                   - Closes ROM file after reading - MT
 * 23 Feb 24         - Fixed bug in read_rom() - MT
 * 24 Feb 24   0.12  - Defined an array of alternative fonts for each style
 *                     of  text required and select the most suitable fonts
 *                     from these alternatives to reduce the dependancy  on
 *                     a single set of fonts - MT
 * 26 Feb 24         - Errors will print a formatted error message and exit
 *                     returning the errno - MT
 * 27 Feb 24         - Set errno to EBFONT if an error occours loading when
 *                     loading a font - MT
 *                   - If the ROM is empty set errno to ENODATA - MT
 *                   - Fixed busy loop 'bug' on newer compilers that do not
 *                     set 'linux' when compiling on Linux - MT
 * 01 Mar 24         - Return the correct error status if an invalid option
 *                     or parameter is passed on the command line - MT
 * 03 Mar 24         - Updated error handling (now passes the  error number
 *                     to the error handler) - MT
 *                   - Updated font sizes for new fonts - MT
 * 04 Mar 24         - Moved the initial window position to the lower left-
 *                     hand side of the display (if the window manager will
 *                     allow it!) - MT
 *                   - Check  that  all error codes are defined and  define
 *                     any that are not - MT
 *                   - Added desktop file - MT
 * 09 Mar 24         - Updated makefile and screenshots - MT
 * 14 Mar 24         - Allow SCALE_HEIGHT and SCALE_WIDTH to be passed from
 *                     command line at compile time - MT
 * 18 Mar 24   0.14  - Embedded missing firmware - MT
 * 29 Mar 24         - Fixed compiler warnings - MT
 * 30 Mar 24         - Corrected number of switches on models with only one
 *                     switch - MT
 * 09 Apr 24         - Removed some unused parameters from display-update()
 *                     function - MT
 *                   - Changed display data structure to store the size and
 *                     position of the bezel and display using a predefined
 *                     XRectangle structure - MT
 *                   - Display structure stores both the original geometery
 *                     and the current position of the display - MT
 *                   - Finally renamed x11-calc-segment to the more correct
 *                     x11-calc-digit - MT
 * 12 Apr 24         - Added command line option to allow window size to be
 *                     increased '--zoom' - MT
 *                   - Added parameter to '--zoom' to allow the scale to be
 *                     adjusted - MT
 *                   - Updated error messages to make the out of range text
 *                     more generic (only German translation changed) - MT
 * 13 Apr 24         - Uses the key height to draw a button with horizontal
 *                     dividing line in the same place regardless of aspect
 *                     ratio - MT
 * 14 Apr 24         - Fixed zoom validation and checks that zoom value has
 *                     been specified - MT
 *                   - Allows the display on the SPICE series to be changed
 *                     to the use european format,  effectively cutting the
 *                     jumper on the power supply board - MT
 * 18 Apr 24         - Checks for undefined labels when updating indicators
 *                     on the display (fixed segmentation fault) - MT
 * 22 Apr 24         - Define display colour separately - MT
 * 23 Apr 24         - Separated out prototypes for error handlers - MT
 *                   - Tidied up include files and removed some (currently)
 *                     redundant code - MT
 * 02 May 24         - Added shortcut keys for 'A-E' on 15C and 11C - MT
 *                   - Keyboard shortcuts enabled on FreeBSD - MT
 * 03 May 24         - Sets the abort flag and interval counter immediately
 *                     before the main loop - MT
 * 04 May 24         - Do not define unused switches - MT
 * 19 May 24         - Remove unnecessary call to set windows size - MT
 * 15 Jun 24         - Sets the application icon to the X windows logo - MT
 * 24 Jul 24         - Updated release meta data - MT
 * 07 Nov 24         - Tidied up comments - MT
 * 20 May 25   0.15  - Tidied up data structure definitions - MT
 * 25 May 25         - Changed normal exit status to EXIT_SUCCESS - MT
 * 11 Jun 25         - Allows multiple breakpoints to be specified - MT
 * 12 Jun 25         - Simplified linear search function (it didn't need to
 *                     be able to handle any data type) - MT
 *                   - Added  error messages for the number of  breakpoints
 *                     and instruction traps - MT
 * 14 Jun 25         - Increased the maximum number of breakpoints - MT
 * 24 Jun 25         - Fixed storage overflow error display - MT
 * 29 Jun 25         - Changed command line option for the european display
 *                     format to '-c' or '--comma' - MT
 * 07 Jul 25         - Fixed regression bug that affected HP12C - MT
 *             0.16  - Finished adding support for HP10 - MT
 *  3 Aug 25   0.17  - Fix display flicker with double buffering - JC
 *                   - Updates display only when buffer is redrawn - MT
 *  9 Aug 25         - Minor changes to fix compilation issues on VAXC - MT
 *                   - Fixed issues with window sizing on DEC Windows - MT
 *                   - Removed redundant variable - MT
 * 11 Aug 25         - Print the program version details before any warning
 *                     messages - MT
 *                   - Increased  the number of ticks between each  display
 *                     update to make the user interface more responsive as
 *                     well as making the number of ticks a multiple of 2 3
 *                     and 4 - MT
 * 14 Aug 25         - Fixed compiler warnings with clang 17.0.6 - MT
 * 16 Aug 25  (0181) - Added command line option to ignore numlock - MT
 * 20 Aug 25         - Added ability to load a saved state from a file -MT
 * 21 Aug 25         - Loading  or saving the current machine state can  be
 *                     done by right clicking on the application window. In
 *                     run mode the user will be prompted to load the state
 *                     from a previously saved copy, while in prgm mode the
 *                     user will be prompted to save the current state to a
 *                     file - MT
 * 22 Aug 25         - Use the PRGM label to set the processor mode for the
 *                     Voyager models (as they don't have a switch)
 *            (0185) - Clear any pending events after loading or saving the
 *                     machine state, this stops the application closing if
 *                     the user tries to close the window when a dialog box
 *                     is open - MT
 * 23 Aug 25   0.18  - Disable display when printer is in TRACE mode - MT
 * 03 Sep 25         - Added a workaround for issues with Flatpak - MT
 * 05 Sep 25         - Implemented file selection dialog using GTK - MT
 * 06 Sep 25         - Reorganized  continuous memory save/restore routines
 *                     and defined the conditional code in the main program
 *                     removing the need for dummy functions - MT
 * 12 Sep 25   0.19  - Added HP55 - MT
 *                   - Improved accuracy of HP55 timer - MT
 * 15 Sep 25         - Fixed errors when compiling on MacOS - MT
 * 20 Sep 25         - Explicitly include X11 keyboard symbols - MT
 *            (0194) - Enable keyboard shortcuts on any UNIX - MT
 * 17 Oct 25         - Added reset option - MT
 * 18 Oct 25         - Added card reader support - KJC
 *                   - Extended breakpoint address range - KJC
 *                   - Retained the (inaccurate) 'continious' memory on the
 *                     HP67 but right click now prompts the user to  insert
 *                     a card file - MT
 *                   - Ignore right click if GTK isn't available - MT
 * 27 Oct 25         - Added  function key labels for HP67 (only shown when
 *                     function keys are enabled) - MT
 * 30 Oct 25  (0201) - Update function key labels and redraw them when  the
 *                     function state changes - MT
 *                   - Window geometry can be specified on the command line
 *                     (size is ignored) - MT
 *                   - Reworked  the window hints.  By default  the  window
 *                     will centred on the screen, but this will usually be
 *                     ignored by the window manager unless the position is
 *                     specified on the command line - MT
 *                   - HP67 will display default function keys labels if no
 *                     program is loaded - MT
 * 01 Nov 25         - Added program card to HP67 - MT
 *                   - Replace all non alphabetic characters with spaces on
 *                     program cards - MT
 * 04 Nov 25         - Program card defined as part of the processor (makes
 *                     it easier to use in the processor code) - MT
 *                   - Initialize fonts early allowing them to be used when
 *                     creating a program card - MT
 * 08 Nov 25         - Can now read the card colours and text labels from a
 *                     card  file if available (both are optional) - MT
 *                   - Changed  command line parser to use strtol() for any
 *                     numeric arguments and allow breakpoints and traps to
 *                     be set using octal or hexadecimal - MT
 * 11 Nov 25  (0211) - Card text ignores any characters after a '.' - MT
 * 12 Nov 25         - Use a label to display program name - MT
 * 16 Nov 25         - The card reader register addresses are now mapped to
 *                     a buffer register allowing the size of the memory to
 *                     be restored to its original value - MT
 * 19 Nov 25   0.22  - Allocates memory registers dynamically - MT
 *                   - The memory size can be specified on the command line
 *                     (very useful when using modified firmware to provide
 *                     enhanced features) - MT
 *                   - Maintain  compatibility with earlier versions of the
 *                     HP67 emulators and versions without extended  memory
 *                     when loading or saving state - MT
 * 22 Nov 25         - Don't use string concatenation to print the compiler
 *                     version - MT
 * 29 Nov 25         - Don't print compiler version if not defined - MT
 * 06 Dec 25   0.23  - Fixed compilation warnings on VAX/VMS - MT
 * 07 Dec 25         - Use int for boolean types instead of char - MT
 *                   - Fixed regression bug affecting card display - MT
 *                   - Saves program card details when exiting - MT
 * 09 Dec 25         - Use MEMORY_MAX to define the maximum memory size -MT
 * 11 Dec 25         - Implemented /RESET command line option - MT
 * 12 Dec 25         - Attempt to keep the interval between display updates
 *                     constant.  This should ensure that emulation runs at
 *                     the same speed is the same on different systems, but
 *                     this depends on the resolution of the delay routines
 *                     to correctly handle very short delay times - MT
 * 22 Dec 25         - Fixed  bug that caused the geometry to be ignored if
 *                     the value was zero - MT
 * 25 Dec 25         - Tidied up comments and updated build - MT
 * 02 Jan 26  (0228) - Removed redundant calls to XCopyArea() - MT
 *             0.24  - Changed the way the display is drawn. Instead of all
 *                     the display buffer being the same size at the window
 *                     everything is drawn using at it's original size  and
 *                     the  contents of the display buffer are scaled up by
 *                     XScaleArea().
 *                   - Increased range of values allowed by  '--zoom' - MT
 * 03 Jan 26         - Resize the window using the mouse wheel - MT
 *                   - Maximum zoom level defined by MAX_ZOOM - MT
 *            (0233) - Use the same code to handle mouse wheel events - MT
 *                   - Ignores mouse wheel events unless the control key is
 *                     pressed - MT
 * 06 Jan 26         - Uses separate functions to zoom in and out - MT
 * 07 Jan 26         - Added keyboard shortcuts to zoom in and out - MT
 *                   - Modified keyboard shortcuts - MT
 *                      Ctrl-C  - Reserved for copy
 *                      Ctrl-R  - Reset
 *                      Ctrl-D  - Display registers
 * 09 Jan 26   0.25  - Allows the user to copy the current display contents
 *                     to the clipboard (they way this actually works under
 *                     X Windows is that the application saves a  temporary
 *                     copy of the data locally ready to be sent to another
 *                     process when it requests it) - MT
 * 10 Jan 26         - Swapped mouse buttons for zoom in and zoom out - MT
 *                   - Disabled  resizing on MacOS because XQuartz does not
 *                     support the mouse wheel or modifying the window size
 *                     using XSetWMNormalHints() - MT
 *                   - Scale display using only the integer scale factor to
 *                     avoid floating point rounding errors - MT
 * 11 Jan 26  (0242) - Fixed  resizing on MacOS (by adding an explicit call
 *                     XResizeWindow()) - NA
 *                   - Added keyboard shortcut to reset windows size - MT
 *                   - Fixed issue with international keyboard layouts that
 *                     affected some keyboard shortcuts - MT
 *                   - Fixed bug that prevented Ctrl-minus from zooming all
 *                     the way out - MT
 * 14 Feb 26   0.26  - Rewrote keyboard decoder using XLookupString() which
 *                     should  address  issues with multinational  keyboard
 *                     layouts - MT
 *                   - Invalid key strokes are now ignored - MT
 * 15 Feb 26         - Enable  keyboard on all operating systems, not  just
 *                     UNIX - MT
 *                   - Don't try to resize the window unless compiling on a
 *                     64-bit processor - MT
 * 22 Feb 26         - Use toupper() on non-UNIX systems to convert command
 *                     line arguments to uppercase - MT
 * 24 Feb 26  (0251) - Fixed bug in command line parser - MT
 * 23 Mar 26         - Holding down Ctrl when pressing ENTER can be used to
 *                     modify the key code passed to the emulator, allowing
 *                     users to access the HP45's timer mode by clicking on
 *                     RCL, then pressing Ctrl and clicking on ENTER - MT
 * 06 Dec 26   0.27  - Keeping  track of mouse and keyboard button  presses
 *                     separately allows two keys to be pressed at the same
 *                     time - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 10 Dec 26         - Disabled vsync as this caused the display to flicker 
 *                     badly on slower machines - MT
 *                   - Enabled bi-linear filtering when resizing the window
 *                     (seems to work even on slower machines) - MT
 *                   - Updated window event handling to ensure the display
 *                     buffer is redrawn on expose and focus events - MT
 *                   - Using a separate display buffer helps to ensure that
 *                     the display is redrawn cleanly - MT
 * 11 Dec 26         - Clear window background - MT
 * 
 *
 * To Do             - Make vsync and bi-linear filtering conditional (need
 *                     to test on older Raspberry Pi models).
 *                   - Parse command line in a separate routine.
 *                   - Must be a better way of handling an arbitrary number
 *                     of switches.
 *                   - Allow VMS users to set breakpoints?
 *                   - Free up allocated memory on exit.
 *                   - Sort out colour mapping.
 *
 */

#define  NAME           "sdl-calc"
#define  VERSION        "0.27"
#define  BUILD          "0259"
#define  DATE           "11 Dec 26"
#define  AUTHOR         "MT"

#define  TICKS          48
#define  MAX_ZOOM       32

#define  False          0
#define  True           1

#include <errno.h>

#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"
#include "sdl-calc-colour.h"
#include "sdl-calc-font.h"
#include "sdl-calc-button.h"
#include "sdl-calc-switch.h"
#include "sdl-calc-label.h"
#include "sdl-calc-card.h"
#include "sdl-calc-icon.h"
#include "sdl-calc.h"
#include "sdl-calc-digit.h"
#include "sdl-calc-display.h"
#include "sdl-calc-cpu.h"
#include "sdl-keyboard.h"
#include "gcc-debug.h"
#include "gcc-wait.h"

#if defined(HP67)
#define  TIMEOUT        TICKS * 4
#define  INTERVAL       TICKS / 4
#elif defined(VOYAGER) || defined(SPICE) || defined(CLASSIC)
#define  TIMEOUT        TICKS * 3
#define  INTERVAL       TICKS / 3
#else
#define  TIMEOUT        TICKS * 2
#define  INTERVAL       TICKS / 2
#endif

void v_version(void)
{
   fprintf(stdout, "%s: Version %s.%s %s", FILENAME, VERSION, BUILD, COMMIT_ID);
#if defined(__compiler__)
   if (strlen(__compiler__)) fprintf(stdout, " %s", __compiler__);
#endif
   if (__DATE__[4] == ' ') fprintf(stdout, " 0"); else fprintf(stdout, " %c", __DATE__[4]);
   fprintf(stdout, "%c %c%c%c %s %s\n", __DATE__[5],
      __DATE__[0], __DATE__[1], __DATE__[2], &__DATE__[9], __TIME__);
}

static int i_zoom_in(SDL_Window *h_window, int i_scale)
{
   if (i_scale < MAX_ZOOM)
   {
      i_scale++;
      SDL_SetWindowSize(h_window, WIDTH + (WIDTH * i_scale) / 8, HEIGHT + (HEIGHT * i_scale) / 8);
   }
   return i_scale;
}

static int i_zoom_out(SDL_Window *h_window, int i_scale)
{
   if (i_scale > 0)
   {
      i_scale--;
      SDL_SetWindowSize(h_window, WIDTH + (WIDTH * i_scale) / 8, HEIGHT + (HEIGHT * i_scale) / 8);
   }
   return i_scale;
}

static int b_search(int *a, int m, int n)
{
   int i_count;
   for (i_count = 0; i_count < n; i_count++)
      if (a[i_count] == m)
         return True;
   return False;
}

/* 
 * set_window_icon()
 * 
 * Sets the window icon using a bitmap.
 * 
 */
 
static void v_set_window_icon(SDL_Window *h_window)
{
   SDL_RWops *h_rw = SDL_RWFromConstMem(c_icon_bitmap, sizeof(c_icon_bitmap));
   if (h_rw != NULL)
   {
      SDL_Surface *h_icon = SDL_LoadBMP_RW(h_rw, 1); /* '1' automatically closes h_rw */
      if (h_icon != NULL)
      {
         SDL_SetWindowIcon(h_window, h_icon);
         SDL_FreeSurface(h_icon);
      }
   }
}

/* 
 * parse_geometry()
 * 
 * A replacement for XParseGeometry(). 
 * 
 */

static int i_parse_geometry(const char *s_geometry, int *p_left, int *p_top, unsigned int *p_width, unsigned int *p_height)  

#define  NO_VALUE       0x0000
#define  WIDTH_VALUE    0x0004
#define  HEIGHT_VALUE   0x0008
#define  X_VALUE        0x0001
#define  Y_VALUE        0x0002
#define  X_NEGATIVE     0x0010
#define  Y_NEGATIVE     0x0020

{
   const char *p_char = s_geometry;
   char *p_end;
   long l_value;
   int i_mask = NO_VALUE;
   int b_valid = True;

   if (*p_char == '\0')  /* Reject empty geometry string */
      b_valid = False;

   if (b_valid && isdigit((unsigned char)*p_char))  /* Check for optional width and height */
   {
      errno = 0;
      l_value = strtol(p_char, &p_end, 10);  /* Convert width value */
      if (errno == ERANGE || l_value > 32767 || (*p_end != 'x' && *p_end != 'X') || !isdigit((unsigned char)*(p_end + 1)))
         b_valid = False;  /* Invalid width or missing 'x' separator */
      else
      {
         *p_width = (unsigned int)l_value;  /* Save parsed width */
         i_mask |= WIDTH_VALUE;
         p_char = p_end + 1;  /* Advance past 'x' separator */

         errno = 0;
         l_value = strtol(p_char, &p_end, 10);  /* Convert height value */
         if (errno == ERANGE || l_value > 32767)
            b_valid = False;  /* Height out of range */
         else
         {
            *p_height = (unsigned int)l_value;  /* Save parsed height */
            i_mask |= HEIGHT_VALUE;
            p_char = p_end;  /* Advance past height digits */
         }
      }
   }

   if (b_valid && (*p_char == '+' || *p_char == '-'))  /* Check for horizontal and vertical offsets */
   {
      int i_sign = (*p_char == '-') ? -1 : 1;  /* Determine sign of horizontal offset */
      if (i_sign < 0) i_mask |= X_NEGATIVE;  /* Flag offset from right edge */
      p_char++;  /* Advance past sign character */

      if (!isdigit((unsigned char)*p_char))
         b_valid = False;  /* Expected digits after sign */
      else
      {
         errno = 0;
         l_value = strtol(p_char, &p_end, 10);  /* Convert horizontal offset */
         if (errno == ERANGE || l_value > 32767)
            b_valid = False;  /* Horizontal offset out of range */
         else
         {
            *p_left = i_sign * (int)l_value;  /* Save signed horizontal offset */
            i_mask |= X_VALUE;
            p_char = p_end;  /* Advance past horizontal offset digits */
         }
      }

      if (b_valid && (*p_char == '+' || *p_char == '-'))  /* Check for optional vertical offset */
      {
         i_sign = (*p_char == '-') ? -1 : 1;  /* Determine sign of vertical offset */
         if (i_sign < 0) i_mask |= Y_NEGATIVE;  /* Flag offset from bottom edge */
         p_char++;  /* Advance past sign character */

         if (!isdigit((unsigned char)*p_char))
            b_valid = False;  /* Expected digits after sign */
         else
         {
            errno = 0;
            l_value = strtol(p_char, &p_end, 10);  /* Convert vertical offset */
            if (errno == ERANGE || l_value > 32767)
               b_valid = False;  /* Vertical offset out of range */
            else
            {
               *p_top = i_sign * (int)l_value;  /* Save signed vertical offset */
               i_mask |= Y_VALUE;
               p_char = p_end;  /* Advance past vertical offset digits */
            }
         }
      }
   }

   if (!b_valid || *p_char != '\0')  /* Reset bitmask if any syntax error or trailing characters remain */
      i_mask = NO_VALUE;

   return i_mask;
}


int main(int argc, char *argv[])
{
   SDL_Window *h_window = NULL;        /* Application window */
   SDL_Renderer *h_renderer = NULL;
   SDL_Texture *h_buffer = NULL;       /* Display buffer */
   SDL_Event x_event;

   struct obutton *h_button[BUTTONS];  /* Array of pointers to buttons */
   struct obutton *h_mouse_pressed = NULL;  /* Pointer to active mouse button */
   struct obutton *h_key_pressed = NULL;    /* Pointer to active keyboard button */
   struct odisplay *h_display;         /* Pointer to display structure */
   oprocessor *h_processor;            /* Pointer to processor structure */

   char *s_title = TITLE;              /* Window title */
   char *s_text;                       /* Text buffer */

   int i_window_top = 0;               /* Window top */
   int i_window_left = 0;              /* Window left */
   unsigned int i_window_width = 0;    /* Window width */
   unsigned int i_window_height = 0;   /* Window height */
   int i_scale = 0;                    /* Window scale factor */

   long l_start;                       /* Start time */
   long l_elapsed;                     /* Elapsed time */

   int b_trace = False;                /* Trace flag */
   int b_step = False;                 /* Single step flag */
   int b_cursor = True;                /* Draw a cursor */
   int b_run = True;                   /* Run flag */
   int b_abort = False;                /* Abort flag */
   int b_numlock = False;              /* Ignore numlock state */
   int b_geometry = False;             /* User specified window position */

#if defined(HP31e) || defined(HP32e) || defined(HP33e) || defined(HP33c) || defined(HP34c) || defined(HP37e) || defined(HP38e) || defined(HP38c)
   int b_euro = False;                 /* Use european display format */
#endif
   unsigned int i_memory_size = MEMORY_SIZE;  /* Number of memory registers */
   int i_breakpoints[] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };  /* Breakpoints */
   int i_offset, i_count, i_index, i_value, i_size;
   int i_delay = -1;                   /* Delay timer */
   int i_ticks = 0;                    /* Tick counter */
   int i_trap = -1;                    /* Trap instruction */

#if defined(CONTINIOUS)
   int b_reset = False;                /* Do not restore state */
   char *s_pathname = NULL;            /* User specified state file */
#endif

#if defined(SWITCHES)
   struct oswitch *h_switch[SWITCHES];
#endif

#if defined(LABELS)
   struct olabel *h_label[LABELS];
#endif

   okeyboard *h_keyboard;              /* Pointer to keyboard structure */

   if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) < 0) v_error(errno, h_err_display, SDL_GetError());  /* Initialise SDL */
   if (TTF_Init() < 0) v_error(errno, h_err_font, TTF_GetError());  /* Initialise SDL_ttf */

   if (!(h_normal_font = h_get_font(s_sans_fonts, 10))) v_error(errno, h_err_font, s_sans_fonts[0]);     /* Load normal font */
   if (!(h_small_font = h_get_font(s_sans_fonts, 9))) v_error(errno, h_err_font, s_sans_fonts[0]);        /* Load small font */
   if (!(h_alternate_font = h_get_font(s_sans_fonts, 8))) v_error(errno, h_err_font, s_sans_fonts[0]);    /* Load alternate font */
   if (!(h_large_font = h_get_font(s_sans_fonts, 11))) v_error(errno, h_err_font, s_sans_fonts[0]);       /* Load large font */

   /* Parse UNIX style command line options */
   b_abort = False;  /* Stop processing command line */
   for (i_count = 1; i_count < argc && (b_abort != True); i_count++)
   {
      if (argv[i_count][0] == '-')
      {
         i_index = 1;
         while (argv[i_count][i_index] != 0)
         {
            switch (argv[i_count][i_index])
            {
            case 'b':  /* Breakpoint */
               if (argv[i_count][i_index + 1] != 0)
                  v_error(EINVAL, h_err_invalid_argument, argv[i_count][i_index + 1]);
               else
                  if (i_count + 1 < argc)
                  {
                     if (strncmp(argv[i_count + 1], "0x", 2) == 0 || strncmp(argv[i_count + 1], "0X", 2) == 0 )  /* Check for a hexadecimal value */
                        i_value = strtol(argv[i_count + 1], &s_text, 16);
                     else
                        i_value = strtol(argv[i_count + 1], &s_text, 8);
                     if (*s_text != '\0')
                        v_error(EINVAL, h_err_invalid_number, argv[i_count + 1]);
                     if ((i_value < 0) || (i_value > ROM_SIZE) || (i_value > 017777) || (errno == ERANGE))  /* Check address range, allow bank - KJC */
                        v_error(EINVAL, h_err_numeric_range, argv[i_count + 1]);
                     else
                     {
                        i_size = sizeof(i_breakpoints) / sizeof(i_breakpoints[0]);  /* Find position in the array to store the breakpoint */
                        for (i_offset = 0; i_offset < i_size && i_breakpoints[i_offset] != i_value && i_breakpoints[i_offset] != -1; i_offset++) {}  /* Find the  position in the array */
                        if (i_offset < i_size)  /* Save it - if there is space! */
                           i_breakpoints[i_offset] = i_value;
                        else
                           v_error(EINVAL, h_err_max_breakpoints);
                        if (i_count + 2 < argc)  /* Remove the parameter from the arguments */
                           for (i_offset = i_count + 1; i_offset < argc - 1; i_offset++)
                              argv[i_offset] = argv[i_offset + 1];
                        argc--;
                     }
                  }
                  else
                     v_error(EINVAL, h_err_missing_argument, argv[i_count]);
               i_index = strlen(argv[i_count]) - 1;
               break;
            case 'i':  /* Trap Instruction */
               if (argv[i_count][i_index + 1] != 0)
                  v_error(EINVAL, h_err_invalid_argument, argv[i_count][i_index + 1]);
               else
                  if (i_count + 1 < argc)
                  {
                     if (strncmp(argv[i_count + 1], "0x", 2) == 0 || strncmp(argv[i_count + 1], "0X", 2) == 0 )  /* Check for a hexadecimal value */
                        i_value = strtol(argv[i_count + 1], &s_text, 16);
                     else
                        i_value = strtol(argv[i_count + 1], &s_text, 8);
                     if (*s_text != '\0')
                        v_error(EINVAL, h_err_invalid_number, argv[i_count + 1]);
                     if ((i_value < 0) || (i_value > 01777) || (errno == ERANGE))  /* Check range */
                        v_error(EINVAL, h_err_numeric_range, argv[i_count + 1]);
                     else
                     {
                        if (i_trap == -1)  /* Save it - if not already defined! */
                           i_trap = i_value;
                        else
                           v_error(EINVAL, h_err_duplicate_option, argv[i_count][i_index]);
                        if (i_count + 2 < argc)  /* Remove the parameter from the arguments */
                           for (i_offset = i_count + 1; i_offset < argc - 1; i_offset++)
                              argv[i_offset] = argv[i_offset + 1];
                        argc--;
                     }
                  }
                  else
                     v_error(EINVAL, h_err_missing_argument, argv[i_count]);
               i_index = strlen(argv[i_count]) - 1;
               break;
            case 'm':  /* Memory registers */
               if (argv[i_count][i_index + 1] != 0)
                  v_error(EINVAL, h_err_invalid_argument, argv[i_count][i_index + 1]);
               else
                  if (i_count + 1 < argc)
                  {
                     i_value = strtol(argv[i_count + 1], &s_text, 0);  /* Auto detect base allow octal, decimal or hexadecimal */
                     if (*s_text != '\0')
                        v_error(EINVAL, h_err_invalid_number, argv[i_count + 1]);
                     if ((i_value < 0) || (i_value < MEMORY_SIZE) || (i_value > MEMORY_MAX) || (errno == ERANGE))  /* Check range */
                        v_error(EINVAL, h_err_numeric_range, argv[i_count + 1]);
                     else
                     {
                        i_memory_size = (unsigned int)i_value;
                        if (i_count + 2 < argc)  /* Remove the parameter from the arguments */
                           for (i_offset = i_count + 1; i_offset < argc - 1; i_offset++)
                              argv[i_offset] = argv[i_offset + 1];
                        argc--;
                     }
                  }
                  else
                     v_error(EINVAL, h_err_missing_argument, argv[i_count]);
               i_index = strlen(argv[i_count]) - 1;
               break;
            case 'r':  /* Read ROM contents  */
               if (argv[i_count][i_index + 1] != 0)
                  v_error(EINVAL, h_err_invalid_argument, argv[i_count][i_index + 1]);
               else
                  if (i_count + 1 < argc)
                  {
                     v_read_rom(i_rom, argv[i_count + 1]);  /* Load user specified ROM */
                     if (i_count + 2 < argc)  /* Remove the parameter from the arguments */
                        for (i_offset = i_count + 1; i_offset < argc - 1; i_offset++)
                           argv[i_offset] = argv[i_offset + 1];
                     argc--;
                  }
                  else
                     v_error(EINVAL, h_err_missing_argument, argv[i_count]);
               i_index = strlen(argv[i_count]) - 1;
               break;

#if defined(HP31e) || defined(HP32e) || defined(HP33e) || defined(HP33c) || defined(HP34c) || defined(HP37e) || defined(HP38e) || defined(HP38c)
            case 'c':  /* Use european display format */
               b_euro = True;
               break;
#endif
            case 's':  /* Start in single step mode */
               b_trace = b_step = True;
               break;
            case 't':  /* Enable tracing */
               b_trace = True;
               break;
            case '-':  /* '--' terminates command line processing */
               i_index = strlen(argv[i_count]);
               if (i_index == 2)
                 b_abort = True;  /* '--' terminates command line processing */
               else
               {
                  /** for (i_index = 0; argv[i_count][i_index]; i_index++)
                     argv[i_count][i_index] = (char)tolower((unsigned char)argv[i_count][i_index]) ;  /* Convert all long options to lowercase before parsing - commented out as I'm not sure this is a good thing */
                  if (!strncmp(argv[i_count], "--cursor", i_index))
                     b_cursor = True;  /* Draw cursor */
                  else if (!strncmp(argv[i_count], "--no-cursor", i_index))
                     b_cursor = False;  /* Don't draw a cursor - unless drawn by the window manager */
#if defined(CONTINIOUS)
                  else if (!strncmp(argv[i_count], "--reset", i_index))
                     b_reset = True;  /* Reset state */
#endif
#if defined(SPICE)
                  else if (!strncmp(argv[i_count], "--comma", i_index))
                     b_euro = True;  /* Use european display format */
                  else if (!strncmp(argv[i_count], "--no-comma", i_index))
                     b_euro = False;  /* Don't use european display format */
#endif
                  else if (!strncmp(argv[i_count], "--numlock", i_index))
                     b_numlock = True;  /* Use number pad - even if numlock is off */
#if defined(__x86_64__) || defined(__amd64__) || defined(__aarch64__) || defined(__arm64__)
                  else if (!strncmp(argv[i_count], "--zoom", i_index))
                  {
                     if (i_count + 1 < argc)
                     {
                        i_value = strtol(argv[i_count + 1], &s_text, 10);
                        if (*s_text != '\0')
                           v_error(EINVAL, h_err_invalid_number, argv[i_count + 1]);
                        if ((i_value < 0) || (i_value > (MAX_ZOOM - 1) / 2) || (errno == ERANGE))  /* Check range */
                           v_error(EINVAL, h_err_numeric_range, argv[i_count + 1]);
                        else
                        {
                           if (i_count + 2 < argc)  /* Remove the parameter from the arguments */
                              for (i_offset = i_count + 1; i_offset < argc - 1; i_offset++)
                                 argv[i_offset] = argv[i_offset + 1];
                           argc--;
                        }
                        i_scale = i_value;
                     }
                     else
                        v_error(EINVAL, h_err_missing_argument, argv[i_count]);
                  }
#endif
                  else if (!strncmp(argv[i_count], "--geometry=", 11))  /* Just check the first 11 characters match */
                  {
                     char *c_geometry = argv[i_count] + 11;
                     char *c_char;

                     for (c_char = c_geometry; *c_char; c_char++)  /* Convert to lowercase before parsing */
                        *c_char = (char)tolower((unsigned char)*c_char);
                     if (i_parse_geometry(c_geometry,  &i_window_left, &i_window_top, &i_window_width, &i_window_height))
                        b_geometry = True;
                     else
                        v_error(EINVAL, h_err_geometry, c_geometry);
                  }
                  else if (!strncmp(argv[i_count], "--geometry", i_index))
                  {
                     if (i_count + 1 < argc)
                     {
                        char *c_geometry = argv[i_count + 1];
                        char *c_char;

                        for (c_char = c_geometry; *c_char; c_char++)  /* Convert to lowercase before parsing */
                           *c_char = (char)tolower((unsigned char)*c_char);
                        if (i_parse_geometry(c_geometry,  &i_window_left, &i_window_top, &i_window_width, &i_window_height))
                        {
                           if (i_count + 2 < argc)  /* Remove the parameter from the arguments */
                              for (int i_offset = i_count + 1; i_offset < argc - 1; i_offset++)
                                 argv[i_offset] = argv[i_offset + 1];
                           argc--;
                           b_geometry = True;
                        }
                        else
                           v_error(EINVAL, h_err_geometry, c_geometry);
                     }
                     else
                        v_error(EINVAL, h_err_missing_argument, argv[i_count]);
                  }
                  else if (!strncmp(argv[i_count], "--version", i_index))
                  {
                     v_version();  /* Display version information */
                     v_usage(stdout, h_msg_licence, &__DATE__[7], AUTHOR);
                     exit(EXIT_SUCCESS);
                  }
                  else if (!strncmp(argv[i_count], "--help", i_index))
                  {
                     v_usage(stdout, h_msg_usage, FILENAME);
                     exit(EXIT_SUCCESS);
                  }
                  else  /* If we get here then the we have an invalid long option */
                     v_error(EINVAL, h_err_unrecognised_option, argv[i_count]);
               }
               i_index--;  /* Leave index pointing at end of string (so argv[i_count][i_index] = 0) */
               break;
            default:  /* If we get here the single letter option is unknown */
               v_error(EINVAL, h_err_invalid_option, argv[i_count][i_index]);
            }
            i_index++;  /* Parse next letter in option */
         }
         if (argv[i_count][1] != 0)
         {
            for (i_offset = i_count; i_offset < argc - 1; i_offset++)
               argv[i_offset] = argv[i_offset + 1];
            argc--; i_count--;
         }
      }
   }

#if defined(CONTINIOUS)
   if (argc > 2) v_error(EINVAL, h_err_invalid_operand);
   if (argc > 1) s_pathname = argv[1];
#else
   if (argc > 1) v_error(EINVAL, h_err_invalid_operand);
#endif

   v_version();  /* Display version information */
   fprintf(stdout, "ROM Size: %4u words \n", ROM_SIZE);
   i_wait(200);

   h_processor = h_processor_create(i_rom, i_memory_size);  /* Create processor */

   i_count = ROM_SIZE;
   while ((i_count > 0) && (i_rom[--i_count] == 0));  /* Check that the ROM isn't empty */
   if (i_count == 0) v_error(ENODATA, h_err_ROM);

   /* If the window position wasn't specified just centre it on the screen - ignored by most window managers but useful in kiosk mode */
   if (!(i_window_left || b_geometry)) i_window_left = SDL_WINDOWPOS_CENTERED;  /* Centre window on screen */
   if (!(i_window_top || b_geometry)) i_window_top = SDL_WINDOWPOS_CENTERED;    /* Centre window on screen */

   SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");  /* Use bilinear scaling */
   h_window = SDL_CreateWindow(s_title, i_window_left, i_window_top,
      WIDTH + (WIDTH * i_scale) / 8, HEIGHT + (HEIGHT * i_scale) / 8,
      SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);  /* Create application window */
   if (!h_window) v_error(errno, h_err_display, SDL_GetError());
   v_set_window_icon(h_window);  /* Set application window icon */

   h_renderer = SDL_CreateRenderer(h_window, -1, SDL_RENDERER_ACCELERATED);  /* Create hardware renderer (disable vsync) */
   if (!h_renderer) h_renderer = SDL_CreateRenderer(h_window, -1, SDL_RENDERER_SOFTWARE);  /* Fall back to software renderer */
   if (!h_renderer) v_error(errno, h_err_display, SDL_GetError());

   SDL_RenderSetLogicalSize(h_renderer, WIDTH, HEIGHT);  /* Scale logical coordinates to window size */
   SDL_ShowCursor(b_cursor ? SDL_ENABLE : SDL_DISABLE);  /* Show or hide mouse cursor */

   h_buffer = SDL_CreateTexture(h_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, WIDTH, HEIGHT);
   if (!h_buffer) v_error(errno, h_err_display, SDL_GetError());

   SDL_SetRenderTarget(h_renderer, h_buffer);
   SDL_SetRenderDrawColor(h_renderer, (BACKGROUND >> 16) & 0xff, (BACKGROUND >> 8) & 0xff, BACKGROUND & 0xff, 255);
   SDL_RenderClear(h_renderer);  /* Fill buffer with background colour (matches XFillRectangle on x_buffer) */

   h_display = h_display_create(0, BEZEL_LEFT, BEZEL_TOP, BEZEL_WIDTH, BEZEL_HEIGHT,
      DISPLAY_LEFT, DISPLAY_TOP, DISPLAY_WIDTH, DISPLAY_HEIGHT, DIGIT_COLOUR, DIGIT_BACKGROUND,
      DISPLAY_BACKGROUND, BEZEL_COLOUR);  /* Create display */

#if defined(HP31e) || defined(HP32e) || defined(HP33e) || defined(HP33c) || defined(HP34c) || defined(HP37e) || defined(HP38e) || defined(HP38c)
   h_display->euro = b_euro;  /* Set european display format */
#endif
   v_init_buttons(h_button);  /* Create buttons */
#if defined(SWITCHES)
   v_init_switches(h_switch);  /* Create switches */
#endif
#if defined(LABELS)
   v_init_labels(h_label);  /* Create labels */
#endif

   h_keyboard = h_keyboard_create();  /* Create keyboard handler */
   v_processor_reset(h_processor);    /* Reset processor */
   h_processor->trace = b_trace;      /* Set trace mode */
   h_processor->step = b_step;        /* Set single step mode */

#if defined(CONTINIOUS)
   if (!b_reset)
   {
      if (s_pathname == NULL)
         v_restore_state(h_processor);  /* Load current saved settings */
      else
         v_read_state(h_processor, s_pathname);  /* Load user specified settings */
   }
#endif

#if defined(SWITCHES)
   if (h_switch[0] != NULL) h_processor->enabled = h_switch[0]->state;  /* Set initial power state */
   if (SWITCHES == 2)  /** To Do - Must be a better way of handling an arbitrary number of switches */
   {
#if defined(HP10)
      switch (h_switch[1]->state)
      {
         case 0: h_processor->print = MANUAL; break;
         case 3: case 1: h_processor->print = NORMAL; break;
         case 2: h_processor->print = TRACE; break;
      }
#elif defined(HP55)
      switch (h_switch[1]->state)
      {
         case 0: h_processor->timer = True; h_processor->mode = False; break;
         case 3: case 1: h_processor->timer = False; h_processor->mode = True; break;
         case 2: h_processor->timer = False; h_processor->mode = False; break;
      }
#else
      if (h_switch[1] != NULL) h_processor->mode = h_switch[1]->state;  /* Set initial prgm/run mode */
#endif
   }
#endif

   b_abort = False;
   l_start = l_now();  /* Get current time */
   i_ticks = 0;

   while (!b_abort)  /* Main program event loop */
   {
      i_ticks--;
      if (i_ticks < 0)
      {
         SDL_SetRenderTarget(h_renderer, h_buffer);
         i_display_update(h_display, h_processor);  /* Update display */
#if defined(HP67)
         if (h_processor->crc[FUNCTION])
         {
            h_processor->card->state = False;  /* Hide the program card */
            for (i_count = 0; i_count < LABELS; i_count++)  /* Update label state and draw labels */
            {
               h_label[i_count]->state = h_processor->crc[FUNCTION];
               i_label_draw(h_renderer, h_label[i_count]);
            }
         }
         else
         {
            h_processor->card->state = True;  /* Display the program card */
            i_card_draw(h_renderer, h_processor->card);  /* Update display */
         }
#endif
         i_display_draw(h_renderer, h_display);  /* Redraw display onto the off-screen buffer */
         SDL_SetRenderTarget(h_renderer, NULL);  /* Switch render target from h_buffer back to the physical window */
         SDL_SetRenderDrawColor(h_renderer, (WORKSPACE >> 16) & 0xff, (WORKSPACE >> 8) & 0xff, WORKSPACE & 0xff, 255);   /* Set colour  */
         SDL_RenderClear(h_renderer);  /* Clear the entire physical window  */
         SDL_RenderCopy(h_renderer, h_buffer, NULL, NULL);  /* Copy entire buffer */
         SDL_RenderPresent(h_renderer);  /* Update display */

         l_elapsed = (l_now() - l_start + 1);
         i_wait(INTERVAL - l_elapsed);  /* Sleep */
         l_start = l_now();  /* Get current time */
         i_ticks = TICKS;  /* Reset timer */
         if (--i_delay == 0) b_abort = True;  /* Delay timer reached zero so exit */
      }

      if (b_search(i_breakpoints, (h_processor->pc & 0x1fff), sizeof(i_breakpoints) / sizeof(i_breakpoints[0])) ||
          (h_processor->rom[h_processor->pc] == i_trap))  /* Check for Breakpoint or Instruction Trap */
      {
         if (!h_processor->trace || !h_processor->step) fprintf(stderr, "** break **\n");
         h_processor->trace = h_processor->step = True;
      }
      if (b_run) v_processor_tick(h_processor);
      if (h_processor->step) b_run = False;

      while (SDL_PollEvent(&x_event))
      {
         switch (x_event.type)
         {
         case SDL_WINDOWEVENT:
            switch (x_event.window.event)
            {
               case SDL_WINDOWEVENT_FOCUS_LOST:
                  {
                     SDL_SetRenderTarget(h_renderer, h_buffer);
                     if (h_mouse_pressed != NULL)  /* Release any active mouse button on focus loss */
                     {
                        h_mouse_pressed->state = False;
                        i_button_draw(h_renderer, h_mouse_pressed);
                        h_mouse_pressed = NULL;
                     }
                     if (h_key_pressed != NULL)  /* Release any active keyboard key on focus loss */
                     {
                        h_key_pressed->state = False;
                        i_button_draw(h_renderer, h_key_pressed);
                        h_key_pressed = NULL;
                     }
                     h_processor->keypressed = False;  /* Don't clear the status bit here!! */
                  }
                  break;

               case SDL_WINDOWEVENT_LEAVE:  /* Mouse moved off window */
               case SDL_WINDOWEVENT_EXPOSED:  /* Window exposed and needs redrawing */
               case SDL_WINDOWEVENT_RESTORED:  /* Window restored from minimized/maximized state */
               case SDL_WINDOWEVENT_FOCUS_GAINED:  /* Window gained keyboard focus */
               case SDL_WINDOWEVENT_RESIZED:  /* Window resized by user or window manager */
               case SDL_WINDOWEVENT_SIZE_CHANGED:  /* Window size changed programmatically */
                  {
                     int i_count;

                     SDL_SetRenderTarget(h_renderer, h_buffer);
                     SDL_SetRenderDrawColor(h_renderer, (BACKGROUND >> 16) & 0xff, (BACKGROUND >> 8) & 0xff, BACKGROUND & 0xff, 255);
                     SDL_RenderClear(h_renderer);  /* Fill buffer with background colour */

                     i_display_draw(h_renderer, h_display);  /* Draw display */
#if defined(LABELS)
                     for (i_count = 0; i_count < LABELS; i_count++)  /* Draw labels */
                        i_label_draw(h_renderer, h_label[i_count]);
#endif
#if defined(SWITCHES)
                     for (i_count = 0; i_count < SWITCHES; i_count++)  /* Draw switches */
                        i_switch_draw(h_renderer, h_switch[i_count]);
#endif
                     for (i_count = 0; i_count < BUTTONS; i_count++)  /* Draw buttons */
                        i_button_draw(h_renderer, h_button[i_count]);
                  }
                  break;
            }
            break;

         case SDL_KEYDOWN:
            if (!((x_event.key.keysym.mod & KeyboardMask) & ~(KMOD_NUM | KMOD_CAPS | KMOD_SHIFT | KMOD_CTRL)))  /* Guard against invalid modifiers */
            {
               if (x_event.key.repeat) break;  /* Ignore auto-repeat so keypressed stays clean */
               v_key_pressed(h_keyboard, &x_event.key, b_numlock);  /* Translate a key code into a character */
               if (x_event.key.keysym.mod & KMOD_CTRL)  /* Process any control keys */
               {
                  switch (x_event.key.keysym.sym)
                  {
                     case SDLK_0:         /* Ctrl-0 to reset window size */
                        i_scale = i_zoom_out(h_window, 1); 
                        break;       
                     case SDLK_KP_PLUS:   /* Ctrl-Plus to increase window size */
                        i_scale = i_zoom_in(h_window, i_scale); 
                        break;
                     case SDLK_KP_MINUS:  /* Ctrl-Minus to decrease window size */
                        i_scale = i_zoom_out(h_window, i_scale); 
                        break;
                     case SDLK_z:         /* Ctrl-Z to exit */
                        b_abort = True; 
                        break;                            
                     case SDLK_t:         /* Ctrl-T to toggle tracing */
                        h_processor->trace = !h_processor->trace; 
                        break;
                     case SDLK_s:         /* Ctrl-S to single step */
                        h_processor->trace = h_processor->step = b_run = True; 
                        break;
                     case SDLK_d:         /* Ctrl-D to display internal CPU registers */
                        v_fprint_registers(stdout, h_processor); 
                        break;
                     case SDLK_q:         /* Ctrl-Q to resume */
                        h_processor->step = !(b_run = True); 
                        break;       
                     case SDLK_c:         /* Ctrl-C to copy to clipboard */
                        SDL_SetClipboardText(s_display_string(h_display)); 
                        break;
                     case SDLK_r:         /* Ctrl-R to reset */
                        v_processor_reset(h_processor);
#if defined(CONTINIOUS)
                        if (s_pathname == NULL) v_restore_state(h_processor);  /* Load current saved settings */
                        else v_read_state(h_processor, s_pathname);  /* Load user specified settings */
#endif
                        b_run = True;
                        break;
                  }
               }
               else
               {
                  for (i_count = 0; i_count < BUTTONS; i_count++)
                  {
                     h_key_pressed = h_button_key_pressed(h_button[i_count], h_keyboard->key);
                     if (h_key_pressed != NULL)
                     {
                        h_key_pressed->state = True;
                        SDL_SetRenderTarget(h_renderer, h_buffer);
                        i_button_draw(h_renderer, h_key_pressed);
                        h_processor->code = h_key_pressed->index;
                        h_processor->keypressed = True;
#if !defined(SWITCHES)
                        if (h_key_pressed->index == 00030)
                           h_processor->enabled = True;  /* Only ON wakes processor from power-off */
                        if (h_processor->enabled)
                           h_processor->sleep = False;    /* Any key wakes processor from light sleep */
#endif
                        break;
                     }
                  }
               }
            }
            break;

         case SDL_KEYUP:
            if (!((x_event.key.keysym.mod & KeyboardMask) & ~(KMOD_NUM | KMOD_CAPS | KMOD_SHIFT)))  /* Note - Ignores control keys here */
            {
               v_key_released(h_keyboard, &x_event.key, b_numlock);
               if (h_key_pressed != NULL && h_keyboard->key == h_key_pressed->key)
               {
                  h_key_pressed->state = False;
                  SDL_SetRenderTarget(h_renderer, h_buffer);
                  i_button_draw(h_renderer, h_key_pressed);
                  h_key_pressed = NULL;
                  if (h_mouse_pressed == NULL)  /* Keep key pressed asserted if mouse still pressed */
                     h_processor->keypressed = False;  /* Don't clear the status bit here!! */
               }
            }
            break;
         case SDL_MOUSEBUTTONDOWN:
            if (x_event.button.button == SDL_BUTTON_LEFT)
            {
               for (i_count = 0; i_count < BUTTONS; i_count++)
               {
                  h_mouse_pressed = h_button_pressed(h_button[i_count], x_event.button.x, x_event.button.y);
                  if (h_mouse_pressed != NULL)
                  {
                     h_mouse_pressed->state = True;
                     SDL_SetRenderTarget(h_renderer, h_buffer);
                     i_button_draw(h_renderer, h_mouse_pressed);
                     if (h_processor->enabled || h_key_pressed == NULL)
                        h_processor->code = h_mouse_pressed->index;
#if defined(HP45)
                     if (SDL_GetModState() & KMOD_CTRL)  /* Check to see if Ctrl key is pressed */
                        if (h_processor->code == 076) h_processor->code = 074;  /* Modify processor code for the enter key if it is - allowing the user to invoke the HP45 timer */
#endif
                     h_processor->keypressed = True;
#if !defined(SWITCHES)
                     if (h_mouse_pressed->index == 00030)
                        h_processor->enabled = True;  /* Only ON wakes processor from power-off */
                     if (h_processor->enabled)
                        h_processor->sleep = False;  /* Any click wakes processor from light sleep */
#endif
                     break;
                  }
               }
#if defined(SWITCHES)
               if (h_mouse_pressed == NULL)  /* It wasn't a button that was pressed check the switches */
               {
                  if (h_switch_pressed(h_switch[0], x_event.button.x, x_event.button.y) != NULL)
                  {
                     h_switch[0]->state = !(h_switch[0]->state);  /* Toggle switch */
                     SDL_SetRenderTarget(h_renderer, h_buffer);
                     i_switch_draw(h_renderer, h_switch[0]);
                     if (h_switch[0]->state)
                     {
                        v_processor_reset(h_processor);  /* Reset the processor */
#if defined(CONTINIOUS)
                        v_restore_state(h_processor);  /* Restore saved settings */
#endif
                     }
                     else
                     {
                        h_processor->enabled = False;  /* Disable the processor */
#if defined(CONTINIOUS)
                        v_backup_state(h_processor);  /* Save current settings */
#endif
                        i_delay = TIMEOUT;  /* Set count down */
                     }
                  }
                  if (SWITCHES == 2 && h_switch_pressed(h_switch[1], x_event.button.x, x_event.button.y) != NULL)  /** To Do - Must be a better way of handling an arbitrary number of switches */
                  {
#if defined(HP10)
                     switch (i_switch_click(h_switch[1]))
                     {
                        case 0: h_processor->print = MANUAL; break;
                        case 3: case 1: h_processor->print = NORMAL; break;
                        case 2: h_processor->print = TRACE; break;
                     }
#elif defined(HP55)
                     switch (i_switch_click(h_switch[1]))
                     {
                        case 0: h_processor->timer = True; h_processor->mode = False; break;
                        case 3: case 1: h_processor->timer = False; h_processor->mode = True; break;
                        case 2: h_processor->timer = False; h_processor->mode = False; break;
                     }
#else
                     h_processor->mode = i_switch_click(h_switch[1]);  /* Update prgm/run switch */
#endif
                     SDL_SetRenderTarget(h_renderer, h_buffer);
                     i_switch_draw(h_renderer, h_switch[1]);
                  }
               }
#endif
            }
            break;

         case SDL_MOUSEBUTTONUP:
            if (x_event.button.button == SDL_BUTTON_LEFT)
            {
               if (h_mouse_pressed != NULL)
               {
                  h_mouse_pressed->state = False;
                  SDL_SetRenderTarget(h_renderer, h_buffer);
                  i_button_draw(h_renderer, h_mouse_pressed);
                  if (h_key_pressed == NULL)  /* Keep keypressed asserted if key still held */
                     h_processor->keypressed = False;  /* Don't clear the status bit here!! */
                  h_mouse_pressed = NULL;
               }
#if defined(SWITCHES)
               else  /* It wasn't a button that was released so check the switches */
                  if (!(h_switch_pressed(h_switch[0], x_event.button.x, x_event.button.y) == NULL))
                     i_delay = -1;  /* Decrement delay timer if switch is held down */
#endif
            }
#if defined(__GTK__)  /* Don't attempt to load/save if GTK isn't available */
#if defined(CONTINIOUS) || defined(HP67)
            if (x_event.button.button == SDL_BUTTON_RIGHT)  /* Right mouse button */
            {
#if defined(HP67)
               h_processor->crc[CARD] = True;               /* Clear at motor start & stop - KJC */
               h_processor->flags[DISPLAY_ENABLE] = False;  /* Disable display while reading card - KJC */
#else
               if (h_processor->mode)
                  v_load_state(h_processor);  /* Load saved state (resets calculator unless cancelled) */
               else
                  v_save_state(h_processor);  /* Save current state */
               b_run = True;
               while (SDL_PollEvent(&x_event)) {}  /* Clear the event queue */
#endif
            }
#endif
#endif
            break;

         case SDL_MOUSEWHEEL:
            if (SDL_GetModState() & KMOD_CTRL)  /* Ignore mouse wheel events unless Ctrl key is pressed */
            {
               if (x_event.wheel.y < 0) i_scale = i_zoom_out(h_window, i_scale);
               else if (x_event.wheel.y > 0) i_scale = i_zoom_in(h_window, i_scale);
            }
            break;

         case SDL_QUIT:
            b_abort = True;
            break;
         }
      }
   }

#if defined(CONTINIOUS)
   v_backup_state(h_processor);  /* Save current settings */
#endif

   TTF_CloseFont(h_normal_font);     /* Free fonts */
   TTF_CloseFont(h_small_font);
   TTF_CloseFont(h_alternate_font);
   TTF_CloseFont(h_large_font);
   TTF_Quit();
   SDL_DestroyTexture(h_buffer);     /* Destroy display buffer */
   SDL_DestroyRenderer(h_renderer);  /* Destroy renderer and window */
   SDL_DestroyWindow(h_window);
   SDL_Quit();

   return EXIT_SUCCESS;
}
