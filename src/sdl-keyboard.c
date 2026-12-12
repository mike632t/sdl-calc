/*
 * sdl-keyboard.c - An SDL keyboard class.
 *
 * Copyright(C) 2021   MT
 *
 * A  very simple keyboard 'class' to translate keystrokes into basic ASCII
 * character codes using the key definitions in keysymdef.h.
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
 * 19 Sep 21    0.1  - Initial version (Cheese House)- MT
 * 03 Jan 21         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 01 Apr 24         - Only attempt to define the keyboard functions if the
 *                     operating  system libraries support the key  symbols
 *                     used to decode a keystroke - MT
 * 20 Apr 24         - Now uses unsigned integer types - MT
 * 22 Apr 24         - Tidied up data types - MT
 * 23 Apr 24         - More changes to data types - MT
 * 16 Aug 25         - Added flag to optionally ignore numlock - MT
 * 15 Sep 25         - Changed bool to char - MT
 * 20 Sep 25         - Explicitly include X11 keyboard symbols - MT
 *                   - Enable keyboard on any UNIX - MT
 * 07 Dec 25         - Use int for boolean types instead of char - MT
 * 03 Jan 26  (0012) - Checks for illegal control key combinations - MT
 * 14 Feb 26    0.2  - Rewritten to use XLookupString(). This should handle
 *                     multinational keyboard layouts properly - MT
 * 15 Feb 29         - Fixed key mapping - MT
 *                   - Enable  keyboard on all operating systems, not  just
 *                     UNIX - MT
 *                   - Check keyboard macros exist before use - MT
 * 24 Feb 26         - Corrected function names - MT
 * 23 Mar 26         - Extended modifier mask detection to handle any named
 *                     modifier key - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 11 Dec 26         - Added support for upper and lowercase letters - MT
 *
 */

#define  NAME           "sdl-calc-keyboard"
#define  VERSION        "0.2"
#define  BUILD          "0020"
#define  DATE           "07 Dec 26"
#define  AUTHOR         "MT"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>

#include "sdl-keyboard.h"

#include "gcc-debug.h"

/*
 * key_decode(keyboard, event, numlock)
 *
 * Attempts to translate key presses into character codes.
 * 
 * Note - Since SDL2 does not provide a way to translate shifted characters
 * all operators must be entered using the numeric keypad.  This limitation
 * avoids any inconsistent behaviour due to different keyboard layouts.
 *
 */

static void v_key_decode(okeyboard *h_keyboard, SDL_KeyboardEvent *x_event, int b_numlock)
{
   int x_keysym = x_event->keysym.sym;
   int b_keypad = b_numlock || (x_event->keysym.mod & KMOD_NUM);

   h_keyboard->keysym = x_keysym;
   h_keyboard->key = '\0';
   h_keyboard->name = SDL_GetKeyName(x_keysym);

   /* Alphabetic keys ('a'-'z' and 'A'-'Z') */
   if (x_keysym >= SDLK_a && x_keysym <= SDLK_z)
   {
      int b_shift = (x_event->keysym.mod & KMOD_SHIFT) != 0;
      int b_caps  = (x_event->keysym.mod & KMOD_CAPS) != 0;
      if (b_shift ^ b_caps)
         h_keyboard->key = toupper((unsigned char)x_keysym);
      else
         h_keyboard->key = (int)x_keysym;
   }

   /* Primary keyboard digits: ignore shifted digits */
   if (x_keysym >= SDLK_0 && x_keysym <= SDLK_9)
   {
      if (!(x_event->keysym.mod & KMOD_SHIFT))
         h_keyboard->key = (int)x_keysym;
   }

   /* Keypad digits and decimal point */
   if (b_keypad)
   {
      if (x_keysym >= SDLK_KP_1 && x_keysym <= SDLK_KP_9)
         h_keyboard->key = '1' + (x_keysym - SDLK_KP_1);
      else if (x_keysym == SDLK_KP_0)
         h_keyboard->key = '0';
      else if (x_keysym == SDLK_KP_PERIOD)
         h_keyboard->key = '.';
   }

   switch (x_keysym)
   {
      case SDLK_SPACE:
         h_keyboard->key = ' ';
         break;
      case SDLK_PERIOD:
         h_keyboard->key = '.';
         break;
      case SDLK_KP_PLUS:
         h_keyboard->key = '+';
         break;
      case SDLK_KP_MINUS:
         h_keyboard->key = '-';
         break;
      case SDLK_KP_DIVIDE:
         h_keyboard->key = '/';
         break;
      case SDLK_KP_MULTIPLY:
         h_keyboard->key = '*';
         break;
      case SDLK_BACKSPACE:
      case SDLK_ESCAPE:
         h_keyboard->key = '\033';
         break;
      case SDLK_RETURN:
      case SDLK_KP_ENTER:
         h_keyboard->key = '\r';
         break;
   }
   debug (
      if (h_keyboard->name && *h_keyboard->name)
         printf("Name = %-12s ", h_keyboard->name);
      else
         printf("Key = %-24s  ", "Unknown");

      if (isprint((unsigned char)h_keyboard->key))
         printf("Char = `%c`  ", h_keyboard->key);
      else
         printf("Char = %-4d ", h_keyboard->key);

      printf("State = %-6d", (int)x_event->keysym.mod);
      printf("Key = %6d  ASCII = %-4d  Code = %-4d  ",
             x_keysym, x_keysym & 0x7f, x_keysym & 0x1f);
      printf("NumLock Flag = %d", b_numlock);

      if (x_keysym == SDLK_BACKSPACE)
         printf("Backspace")
   );
}

void v_key_pressed(okeyboard *h_keyboard, SDL_KeyboardEvent *x_event, int b_numlock)
{
   v_key_decode(h_keyboard, x_event, b_numlock);
}

void v_key_released(okeyboard *h_keyboard, SDL_KeyboardEvent *x_event, int b_numlock)
{
   v_key_decode(h_keyboard, x_event, b_numlock);
}

okeyboard *h_keyboard_create(void)
{
   okeyboard *h_keyboard;
   if ((h_keyboard = malloc(sizeof(*h_keyboard))) != NULL)
   {
      h_keyboard->key = '\0';
      h_keyboard->name = NULL;
      h_keyboard->keysym = 0;
   }
   return h_keyboard;
}
