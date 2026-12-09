/*
 * sdl-calc-display.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * Display functions.
 *
 * Contains  the  functions needed to create and draw a multi  digit  seven
 * segment display.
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
 * 14 Jul 13         - Initial version - MT
 * 15 Dec 18         - Changed debug macro and added an error macro - MT
 * 23 Aug 20         - Removed the error macro - MT
 * 30 Aug 20         - Base  the number of display segments on the  maximum
 *                     number of digits in the display - MT
 * 08 Aug 21         - Tidied up spelling errors in the comments - MT
 * 26 Aug 21         - Updated  the display routines to use the contents of
 *                     the A and B registers - MT
 *                   - Reversed  order of nibbles in the registers to match
 *                     the  actual processor numbering (when  the  register
 *                     format  says  the  left  hand  nibble  is  the  most
 *                     significant means it!) - MT
 * 30 Aug 21         - Checks that the display is enabled when updating the
 *                     display- MT
 *                   - Removed unused variables - MT
 * 10 Sep 21         - Updated  lookup  table with codes  used  to  display
 *                     error messages - MT
 *  1 Oct 21         - Converted flags to Boolean variables - MT
 * 17 Oct 21         - Size of each digit depends on the number digits - MT
 *                   - Uses separate display decoders used depending on the
 *                     number of digits - MT
 * 19 Oct 21         - Fixed display of program steps Spice series - MT
 * 20 Oct 21         - Conditionally  compiles the display formatting  code
 *                     for the SPICE or WOODSTOCK series machines - MT
 * 29 Oct 21         - Fixed bug is SPICE display, only shows minus sign if
 *                     there are two consecutive commas in the display - MT
 * 16 Nov 21         - Can now define the horizontal and vertical scales to
 *                     independently of each other - MT
 * 20 Dec 21         - Updated display for HP67 - MT
 * 21 Dec 21         - Only displays warning messages if DEBUG is true - MT
 * 22 Dec 21         - Uses model numbers for conditional compilation - MT
 * 03 Jan 21         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 29 Jan 22         - Added an optional bezel to the display - MT
 * 20 Feb 22         - Now supports the 10C, 11C, 12C, 15C and 16C - MT
 * 01 Mar 22         - Fixed digit 3 (11C, 12C, 15C and 16C) - MT
 * 01 Mar 22         - Fixed digits 4 and 10 (11C, 12C, 15C and 16C) tested
 *                     all digits now work as expected - MT
 * 12 Mar 22         - Added display annunciators - MT
 * 11 Dec 22         - Renamed models with continuous memory and added HP25
 *                     HP33E, and HP38E - MT
 * 24 Dec 21         - Simplified the display creation routine by using the
 *                     number digits to determine the size and position  of
 *                     each digit in the display - MT
 *                   - Added dummy digit to the HP10 display - MT
 * 26 Oct 23         - Use the display enabled property to hide the display
 *                     if it should be blank, eg when in print mode - MT
 * 03 Mar 24         - Updated error handling (now passes the  error number
 *                     to the error handler) - MT
 * 09 Apr 24         - Removed some unused parameters from display-update()
 *                     function - MT
 *                   - Changed display data structure to store the size and
 *                     position of the bezel and display using a predefined
 *                     XRectangle structure - MT
 *                   - Display structure stores both the original  geometry
 *                     and the current position of the display - MT
 *                   - Finally renamed x11-calc-segment to the more correct
 *                     x11-calc-digit - MT
 * 18 Apr 24         - Checks for undefined labels when updating indicators
 *                     on the display (fixed segmentation fault) - MT
 * 22 Apr 24         - Shortened long lines - MT
 * 23 Apr 24         - Separated out prototypes for error handlers - MT
 * 24 Jun 25         - Fixed storage overflow error display - MT
 * 29 Jun 25         - Simplified the SPICE series display decoder - MT
 *                   - Added support for European display formats for SPICE
 *                     series - MT
 * 07 Jul 25         - Fixed regression bug that affected HP12C - MT
 * 22 Aug 25         - Use the PRGM label to set the processor mode for the
 *                     HP10C, HP11C, HP12C, HP15C and HP16C (since they  do
 *                     not have a mode switch) - MT
 * 23 Aug 25         - Disable display when printer is in TRACE mode - MT
 *                   - Deleted 'Enabled' property as it isn't needed - MT
 *            (0046) - Sets processor mode correctly - MT
 * 14 Sep 25         - Display  decoder for HP35, HP45, HP70, HP80 and HP55
 *                     completely rewritten to handle the timer and program
 *                     modes - MT
 *                   - HP55 now displays the timer using colons to separate
 *                     hours, minutes and seconds - MT
 * 01 Nov 25         - Added cards - MT
 *                   - Fixed label properties - MT
 * 08 Jan 26         - Defined  display_string() to return a string showing
 *                     the display - MT
 * 11 Jan 26         - Fixed issues with copying text (display masks parsed
 *                     correctly on voyager models) - MT
 * 15 Mar 26         - Copy now includes commas for voyager models - MT
 * 06 Dec 26         - Do not display labels unless they are enabled (stops
 *                     GRAD erasing RAD - MT
 *                   - Fixed annunciator mapping for HP10C - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 *
 */

#define NAME           "x11-calc-display"
#define BUILD          "0056"
#define DATE           "07 Dec 26"
#define AUTHOR         "MT"

#include <errno.h>

#include <stdlib.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"

#include "sdl-calc-card.h"
#include "sdl-calc-label.h"
#include "sdl-calc-switch.h"
#include "sdl-calc-button.h"
#include "sdl-calc-font.h"

#include "sdl-calc-digit.h"
#include "sdl-calc-display.h"
#include "sdl-calc-cpu.h"

#include "sdl-calc.h"

#include "gcc-debug.h"

static void v_set_colour(SDL_Renderer *h_renderer, unsigned int i_colour)
{
   SDL_SetRenderDrawColor(h_renderer,
      (i_colour >> 16) & 0xff,
      (i_colour >> 8) & 0xff,
      i_colour & 0xff,
      255);
}
struct odisplay *h_display_create(int i_index, int i_left, int i_top, int i_width, int i_height,
   int i_display_left, int i_display_top, int i_display_width, int i_display_height,
   unsigned int i_foreground, unsigned int i_background, unsigned int i_fill, unsigned int i_border)
{
   struct odisplay *h_display;
   int i_count, i_offset, i_size;

   if ((h_display = malloc(sizeof(*h_display))) == NULL)
      v_error(errno, h_err_memmory_alloc, __FILE__, __LINE__);
   h_display->index = i_index;

   h_display->bezel_position.x = i_left;
   h_display->bezel_position.y = i_top;
   h_display->bezel_position.w = i_width;
   h_display->bezel_position.h = i_height;
   h_display->display_position.x = i_display_left;
   h_display->display_position.y = i_display_top;
   h_display->display_position.w = i_display_width;
   h_display->display_position.h = i_display_height;
#if defined(HP31e) || defined(HP32e) || defined(HP33e) || defined(HP33c) || defined(HP34c) || defined(HP37e) || defined(HP38e) || defined(HP38c)
   h_display->euro = 0;
#endif
   h_display->foreground = i_foreground;
   h_display->background = i_background;
   h_display->fill = i_fill;
   h_display->border = i_border;

   h_display->bezel_geometry = h_display->bezel_position;
   h_display->display_geometry = h_display->display_position;

   i_size = ((i_display_width - 1) / DIGITS);
   i_offset = (i_display_width - (i_size * DIGITS)) / 2;
   i_offset = i_offset + i_left + i_display_left + 1;

   for (i_count = 0; i_count < DIGITS; i_count++)
   {
      h_display->digit[i_count] = h_digit_create(i_count, 0,
         (i_offset + i_size * i_count),
         i_top + i_display_top + (i_display_height - (i_height / 2)) / 2,
         (i_size - 2), (i_height / 2),
         i_foreground, i_background);
      h_display->digit[i_count]->mask = DISPLAY_SPACE;
   }

#if defined(HP10c) || defined(HP11c) || defined(HP12c) || defined(HP15c) || defined(HP16c)
   {
      int i_descent = -TTF_FontDescent(h_alternate_font);
      int i_ascent  = TTF_FontAscent(h_alternate_font);
      int i_start;

      i_height = i_ascent + i_descent;
      i_top += i_display_top + i_display_height - i_height - 3;  /* Leave a margin at the bottom */
      i_start = i_left + i_display_left;
      i_left = i_start;

      i_width = 1 + i_text_width(h_alternate_font, "USER ", 5) * SCALE_WIDTH;
      h_display->label[0] = h_label_create(001, "USER ", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, "f ", 2) * SCALE_WIDTH;
      h_display->label[1] = h_label_create(002, "f ", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, "g ", 2) * SCALE_WIDTH;
      h_display->label[2] = h_label_create(003, "g ", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, "BEGIN ", 6) * SCALE_WIDTH;
      h_display->label[3] = h_label_create(004, "BEGIN ", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, "  RAD", 5) * SCALE_WIDTH;
      h_display->label[4] = h_label_create(005, "  RAD", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_width = 1 + i_text_width(h_alternate_font, " GRAD", 5) * SCALE_WIDTH;
      h_display->label[5] = h_label_create(006, " GRAD", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, " D.MY", 5) * SCALE_WIDTH;
      h_display->label[6] = h_label_create(007, " D.MY", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, " C", 2) * SCALE_WIDTH;
      h_display->label[7] = h_label_create(010, " C", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;
      i_width = 1 + i_text_width(h_alternate_font, " PRGM", 5) * SCALE_WIDTH;
      h_display->label[8] = h_label_create(011, " PRGM", h_alternate_font, i_left, i_top,
         i_width, i_height, i_foreground, i_background, LABEL_ALIGN_CENTER, 0, 0);
      i_left += i_width;

      i_offset = (i_display_width - (i_left - i_start)) / 2;  /* Adjust offset to centre indicators on display. */
      for (i_count = 0; i_count < INDECATORS; i_count++)
      {
         h_display->label[i_count]->position.x += i_offset;
         h_display->label[i_count]->geometry.x += i_offset;
      }
   }
#endif


   return h_display;
}
int i_display_draw(SDL_Renderer *h_renderer, struct odisplay *h_display)
{
   int i_count;
   SDL_Rect o_rect;

   if (h_display->display_position.y != 0 || h_display->display_position.x != 0 ||
       h_display->display_position.w != h_display->bezel_position.w ||
       h_display->display_position.h != h_display->bezel_position.h)
   {
      v_set_colour(h_renderer, h_display->border);
      SDL_RenderFillRect(h_renderer, &h_display->bezel_position);
   }

   v_set_colour(h_renderer, h_display->fill);
   o_rect = (SDL_Rect){
      h_display->bezel_position.x + h_display->display_position.x,
      h_display->bezel_position.y + h_display->display_position.y,
      h_display->display_position.w,
      h_display->display_position.h
   };
   SDL_RenderFillRect(h_renderer, &o_rect);

   for (i_count = 0; i_count < DIGITS; i_count++)
      if (h_display->digit[i_count] != NULL)
         i_digit_draw(h_renderer, h_display->digit[i_count]);

#if defined(HP10c) || defined(HP11c) || defined(HP12c) || defined(HP15c) || defined(HP16c)
   for (i_count = 0; i_count < INDECATORS; i_count++)
      if (!(h_display->label[i_count] == NULL) && h_display->label[i_count]->state) i_label_draw(h_renderer, h_display->label[i_count]);
#endif

   return 1;
}

int i_display_resize(struct odisplay *h_display, float f_scale)
{
   int i_count;

   h_display->bezel_position.x = h_display->bezel_geometry.x * f_scale;
   h_display->bezel_position.y = h_display->bezel_geometry.y * f_scale;
   h_display->bezel_position.w = h_display->bezel_geometry.w * f_scale;
   h_display->bezel_position.h = h_display->bezel_geometry.h * f_scale;

   h_display->display_position.x = h_display->display_geometry.x * f_scale;
   h_display->display_position.y = h_display->display_geometry.y * f_scale;
   h_display->display_position.w = h_display->display_geometry.w * f_scale;
   h_display->display_position.h = h_display->display_geometry.h * f_scale;

   for (i_count = 0; i_count < DIGITS; i_count++)
      if (h_display->digit[i_count] != NULL)
         i_digit_resize(h_display->digit[i_count], f_scale);

#if defined(HP10c) || defined(HP11c) || defined(HP12c) || defined(HP15c) || defined(HP16c)
   for (i_count = 0; i_count < INDECATORS; i_count++)
   {
      if (h_display->label[i_count] != NULL)
      {
         h_display->label[i_count]->position.x = h_display->label[i_count]->geometry.x * f_scale;
         h_display->label[i_count]->position.y = h_display->bezel_position.y + h_display->display_position.y +
            h_display->display_position.h - h_display->label[i_count]->geometry.h * f_scale;
         h_display->label[i_count]->position.w = h_display->label[i_count]->geometry.w * f_scale;
         h_display->label[i_count]->position.h = h_display->label[i_count]->geometry.h * f_scale;
      }
   }
#endif
   return 0;
}
int i_display_update(struct odisplay *h_display, oprocessor *h_processor)
{
#if defined(HP67) || defined(HP19c)
   int i_count;
   static int c_digits [] =
   {
      DISPLAY_ZERO, DISPLAY_ONE, DISPLAY_TWO, DISPLAY_THREE, DISPLAY_FOUR, DISPLAY_FIVE, DISPLAY_SIX, DISPLAY_SEVEN,
      DISPLAY_EIGHT, DISPLAY_NINE, DISPLAY_r, DISPLAY_C, DISPLAY_o, DISPLAY_d, DISPLAY_E, DISPLAY_SPACE
   };

   for (i_count = 0; i_count < DIGITS; i_count++)
   {
      if (h_display->digit[i_count] != NULL)
      {
         if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
         {
            switch (i_count)
            {
            case 0:
               break;
            case 12:
               if (h_processor->reg[A_REG]->nibble[REG_SIZE - i_count] == 0x0F)
                  h_display->digit[i_count]->mask = DISPLAY_SPACE;
               else
               {
                  if (h_processor->reg[A_REG]->nibble[REG_SIZE - i_count] & 0x01)
                     h_display->digit[0]->mask = DISPLAY_SPACE;
                  else
                     h_display->digit[0]->mask = DISPLAY_MINUS;
                  if (h_processor->reg[A_REG]->nibble[REG_SIZE - i_count] >> 1)
                     h_display->digit[i_count]->mask = DISPLAY_MINUS;
                  else
                     h_display->digit[i_count]->mask = DISPLAY_SPACE;
               }
               break;
            default:
               switch (h_processor->reg[B_REG]->nibble[REG_SIZE - i_count] & 0x0F)
               {
               case 0x03:
                  h_display->digit[i_count]->mask = DISPLAY_DECIMAL;
                  break;
               case 0x0F:
               case 0x02:
               case 0x01:
                  h_display->digit[i_count]->mask = DISPLAY_SPACE;
                  break;
               case 0x09:
               case 0x04:
               case 0x00:
                  h_display->digit[i_count]->mask = c_digits[h_processor->reg[A_REG]->nibble[REG_SIZE - i_count]];
                  break;
               default:
                  debug(v_fprint_registers(stderr, h_processor);
                  v_warning("Unexpected output format specified in %s line : %d\n", __FILE__, __LINE__));
               }
            }
         }
         else
            h_display->digit[i_count]->mask = DISPLAY_SPACE;
      }
   }
#elif defined(HP35) || defined(HP80) || defined(HP45) || defined(HP70) || defined(HP55)
   int i_count, i_offset;
   static int c_digits [] =
   {
      DISPLAY_ZERO, DISPLAY_ONE, DISPLAY_TWO, DISPLAY_THREE, DISPLAY_FOUR, DISPLAY_FIVE,
      DISPLAY_SIX, DISPLAY_SEVEN, DISPLAY_EIGHT, DISPLAY_NINE
   };

   if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
   {
      i_offset = 0;
      i_count = DIGITS;
      while ((i_offset < REG_SIZE) && (i_count > 0))
      {
         i_count--;
         switch (h_processor->reg[B_REG]->nibble[i_offset])
         {
         case 9:
            h_display->digit[i_count]->mask = DISPLAY_SPACE;
            break;
         case 6:
         case 2:
            if (h_processor->reg[B_REG]->nibble[i_offset] == 2)
               h_display->digit[i_count]->mask = DISPLAY_DECIMAL;
            else
               h_display->digit[i_count]->mask = DISPLAY_COLON;
            i_count--;
         case 0:
            if (i_count >= 0)
               switch (i_count)
               {
               case 12:
               case 0:
                  if (h_processor->reg[A_REG]->nibble[i_offset] == 9)
                     h_display->digit[i_count]->mask = DISPLAY_MINUS;
                  else
                     h_display->digit[i_count]->mask = DISPLAY_SPACE;
               break;
               default:
                  h_display->digit[i_count]->mask = c_digits[h_processor->reg[A_REG]->nibble[i_offset]];
               }
            break;
         default:
            debug(v_fprint_registers(stderr, h_processor);
            v_warning("Unexpected output format specified in %s line : %d\n", __FILE__, __LINE__));
         }
         i_offset++;
      }
   }
   else
   {
      for (i_count = 0; i_count < DIGITS; i_count++)
         if (h_display->digit[i_count] != NULL)
            h_display->digit[i_count]->mask = DISPLAY_SPACE;
   }
#elif defined(HP31e) || defined(HP32e) || defined(HP33e) || defined(HP33c) || defined(HP34c) || defined(HP37e) || defined(HP38e) || defined(HP38c)
   int i_count;
   static int c_digits [] =
   {
      DISPLAY_ZERO, DISPLAY_ONE, DISPLAY_TWO, DISPLAY_THREE, DISPLAY_FOUR, DISPLAY_FIVE, DISPLAY_SIX, DISPLAY_SEVEN,
      DISPLAY_EIGHT, DISPLAY_NINE, DISPLAY_r, DISPLAY_c, DISPLAY_o, DISPLAY_P, DISPLAY_E, DISPLAY_SPACE
   };

   for (i_count = 0; i_count < DIGITS; i_count++)
   {
      if (h_display->digit[i_count] != NULL)
      {
         if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
         {
            if (i_count == 0)
               h_display->digit[i_count]->mask = DISPLAY_SPACE;
            else
               h_display->digit[i_count]->mask = c_digits[h_processor->reg[A_REG]->nibble[REG_SIZE - 1 - i_count]];
            if ((h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x04) != 0)
            {
               if (i_count > 1)
               {
                  if (h_processor->reg[A_REG]->nibble[REG_SIZE - 1 - i_count] == 0x9)
                     h_display->digit[i_count]->mask = DISPLAY_MINUS;
                  else
                     h_display->digit[i_count]->mask = DISPLAY_SPACE;
               }
               else
               {
                  if (i_count == 1)
                     h_display->digit[0]->mask = DISPLAY_MINUS;
                  else
                     h_display->digit[i_count]->mask = DISPLAY_SPACE;
               }
            }
            if ((h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x01) != 0)
            {
               if (i_count != 0)
               {
                  if (h_display->euro)
                  {
                     h_display->digit[i_count]->mask = (h_display->digit[i_count]->mask & DISPLAY_EIGHT) | DISPLAY_COMMA;
                     if ((h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x02) != 0)
                        h_display->digit[i_count]->mask = (h_display->digit[i_count]->mask & DISPLAY_EIGHT) | DISPLAY_DECIMAL;
                  }
                  else
                  {
                     h_display->digit[i_count]->mask = (h_display->digit[i_count]->mask & DISPLAY_EIGHT) | DISPLAY_DECIMAL;
                     if ((h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x02) != 0)
                        h_display->digit[i_count]->mask = (h_display->digit[i_count]->mask & DISPLAY_EIGHT) | DISPLAY_COMMA;
                  }
               }
            }
            else
            {
               if (i_count != 0)
                  if ((h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x02) != 0)
                     if ((h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x04) == 0)
                        h_display->digit[i_count]->mask = (h_display->digit[i_count]->mask & DISPLAY_EIGHT) | DISPLAY_COMMA;

               if (h_processor->reg[B_REG]->nibble[REG_SIZE - 3] == 0x02)
                  h_display->digit[0]->mask = DISPLAY_MINUS;
            }
         }
         else
            h_display->digit[i_count]->mask = DISPLAY_SPACE;
      }
   }
#elif defined(HP10)
   int i_count, i_offset;
   static int c_digits [] =
   {
      DISPLAY_ZERO, DISPLAY_ONE, DISPLAY_TWO, DISPLAY_THREE, DISPLAY_FOUR, DISPLAY_FIVE, DISPLAY_SIX, DISPLAY_SEVEN,
      DISPLAY_EIGHT, DISPLAY_NINE, DISPLAY_r, DISPLAY_DECIMAL, DISPLAY_o, DISPLAY_MINUS, DISPLAY_E, DISPLAY_SPACE
   };

   i_offset = REG_SIZE - DIGITS + 1;
   for (i_count = 0; i_count < DIGITS - 1; i_count++)
   {
      if (h_display->digit[i_count] != NULL)
      {
         if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled && (h_processor->print != TRACE))
            h_display->digit[i_count]->mask = c_digits[h_processor->reg[A_REG]->nibble[REG_SIZE - i_offset - i_count - 1]];
         else
            h_display->digit[i_count]->mask = DISPLAY_SPACE;
      }
   }
#elif defined(HP10c) || defined(HP11c) || defined(HP12c) || defined(HP15c) || defined(HP16c)
   int i_count, i_counter;
#if defined(HP10c)
   static int i_map [DIGITS][9][3] =
   {
      {{ 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, {10, 11,  4}, { 0,  0,  0}, { 0,  0,  0}},
      {{10, 10,  8}, {10, 10,  4}, {10, 11,  1}, {10, 11,  8}, {10, 11,  2}, {10, 10,  2}, {10, 10,  1}, {10, 12,  2}, {10, 12,  1}},
      {{10,  3,  8}, {10,  3,  4}, {10,  4,  1}, {10, 12,  8}, {10,  4,  2}, {10,  3,  2}, {10,  3,  1}, {10, 13,  2}, {10, 13,  1}},
      {{10,  2,  2}, {10,  2,  1}, {10,  2,  4}, {10, 13,  8}, {10,  2,  8}, {10,  1,  8}, {10,  1,  4}, {10,  6,  2}, {10,  6,  1}},
      {{10,  7,  2}, {10,  7,  1}, {10,  7,  4}, {10,  4,  8}, {10,  7,  8}, {10,  6,  8}, {10,  6,  4}, {10,  8,  2}, {10,  8,  1}},
      {{10,  9,  2}, {10,  9,  1}, {10,  9,  4}, {10,  5,  2}, {10,  9,  8}, {10,  8,  8}, {10,  8,  4}, {10,  5,  8}, {10,  5,  4}},
      {{ 9, 13,  2}, { 9, 13,  1}, { 9, 13,  4}, { 9,  1,  8}, { 9, 13,  8}, { 9, 12,  8}, { 9, 12,  4}, { 9, 12,  2}, { 9, 12,  1}},
      {{ 9, 11,  2}, { 9, 11,  1}, { 9, 11,  4}, { 9,  2,  2}, { 9, 11,  8}, { 9, 10,  8}, { 9, 10,  4}, { 9, 10,  2}, { 9, 10,  1}},
      {{ 9,  9,  2}, { 9,  9,  1}, { 9,  9,  4}, { 9,  2,  8}, { 9,  9,  8}, { 9,  8,  8}, { 9,  8,  4}, { 9,  4,  2}, { 9,  4,  1}},
      {{ 9,  7,  8}, { 9,  7,  4}, { 9,  8,  1}, { 9,  3,  8}, { 9,  8,  2}, { 9,  7,  2}, { 9,  7,  1}, { 9,  3,  2}, { 9,  3,  1}},
      {{ 9,  6,  2}, { 9,  6,  1}, { 9,  6,  4}, { 9,  4,  8}, { 9,  6,  8}, { 9,  5,  8}, { 9,  5,  4}, { 9,  5,  2}, { 9,  5,  1}}
   };

   for (i_count = 0; i_count < INDECATORS; i_count++)
      if (h_display->label[i_count] != NULL)
         h_display->label[i_count]->state = 0;

   if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
   {
      h_display->label[0]->state = (h_processor->mem[10]->nibble[12] & 0x4); /* USER  */
      h_display->label[1]->state = (h_processor->mem[10]->nibble[13] & 0x4); /* f     */
      h_display->label[2]->state = (h_processor->mem[10]->nibble[4]  & 0x4); /* g     */
      h_display->label[3]->state = (h_processor->mem[9]->nibble[1]   & 0x4); /* BEGIN */
      h_display->label[4]->state = (h_processor->mem[9]->nibble[2]   & 0x1); /* RAD   */
      h_display->label[5]->state = (h_processor->mem[9]->nibble[1]   & 0x4); /* GRAD  */
      h_display->label[6]->state = (h_processor->mem[9]->nibble[03]  & 0x4); /* D.MY  */
      h_display->label[7]->state = (h_processor->mem[10]->nibble[5]  & 0x1); /* C     */
      h_display->label[8]->state = (h_processor->mem[9]->nibble[4]   & 0x4); /* PRGM  */
   }
#else
   static int i_map [DIGITS][9][3] =
   {
      {{ 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 0,  0,  0}, { 9, 11,  4}, { 0,  0,  0}, { 0,  0,  0}},
      {{ 9,  5,  2}, { 9,  5,  1}, { 9,  4,  4}, { 9, 11,  8}, { 9,  4,  8}, { 9,  5,  8}, { 9,  5,  4}, { 9,  9,  8}, { 9,  9,  4}},
      {{ 9,  6,  8}, { 9,  6,  4}, { 9,  6,  1}, { 9,  4,  2}, { 9,  6,  2}, { 9,  7,  2}, { 9,  7,  1}, { 9,  3,  8}, { 9,  3,  4}},
      {{ 9, 12,  8}, { 9, 12,  4}, { 9, 12,  1}, { 9,  3,  2}, { 9, 12,  2}, { 9, 13,  2}, { 9, 13,  1}, { 9, 13,  8}, { 9, 13,  4}},
      {{ 9,  8,  2}, { 9,  8,  1}, { 9,  7,  4}, { 9,  2,  2}, { 9,  7,  8}, { 9,  8,  8}, { 9,  8,  4}, { 9,  9,  2}, { 9,  9,  1}},
      {{ 9, 10,  8}, { 9, 10,  4}, { 9, 10,  1}, { 9,  1,  8}, { 9, 10,  2}, { 9, 11,  2}, { 9, 11,  1}, { 9,  2,  8}, { 9,  2,  4}},
      {{10,  2,  8}, {10,  2,  4}, {10,  2,  1}, {10,  3,  8}, {10,  2,  2}, {10,  3,  2}, {10,  3,  1}, {10,  4,  2}, {10,  4,  1}},
      {{10,  5,  2}, {10,  5,  1}, {10,  4,  4}, {10,  1,  8}, {10,  4,  8}, {10,  5,  8}, {10,  5,  4}, {10,  6,  2}, {10,  6,  1}},
      {{10,  7,  2}, {10,  7,  1}, {10,  6,  4}, {10,  9,  8}, {10,  6,  8}, {10,  7,  8}, {10,  7,  4}, {10,  9,  2}, {10,  9,  1}},
      {{10, 11,  8}, {10, 11,  4}, {10, 11,  1}, {10,  8,  2}, {10, 11,  2}, {10, 12,  2}, {10, 12,  1}, {10,  8,  8}, {10,  8,  4}},
      {{10, 13,  2}, {10, 13,  1}, {10, 12,  4}, {10, 10,  2}, {10, 12,  8}, {10, 13,  8}, {10, 13,  4}, {10, 10,  8}, {10, 10,  4}}
   };

   for (i_count = 0; i_count < INDECATORS; i_count++)
      if (h_display->label[i_count] != NULL)
         h_display->label[i_count]->state = 0;

   if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
   {
      h_display->label[0]->state = (h_processor->mem[9]->nibble[4]   & 0x1); /* USER  */
      h_display->label[1]->state = (h_processor->mem[9]->nibble[3]   & 0x1); /* f     */
      h_display->label[2]->state = (h_processor->mem[9]->nibble[2]   & 0x1); /* g     */
      h_display->label[3]->state = (h_processor->mem[9]->nibble[1]   & 0x4); /* BEGIN */
      h_display->label[4]->state = (h_processor->mem[10]->nibble[1]  & 0x4); /* RAD   */
      h_display->label[5]->state = (h_processor->mem[10]->nibble[3]  & 0x4); /* GRAD  */
      h_display->label[6]->state = (h_processor->mem[10]->nibble[9]  & 0x4); /* D.MY  */
      h_display->label[7]->state = (h_processor->mem[10]->nibble[8]  & 0x1); /* C     */
      h_display->label[8]->state = (h_processor->mem[10]->nibble[10] & 0x1); /* PRGM  */
   }
#endif
   for (i_count = 0; i_count < DIGITS; i_count++)
   {
      if (h_display->digit[i_count] != NULL)
      {
         h_display->digit[i_count]->mask = DISPLAY_SPACE;
         if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
         {
            for (i_counter = 0; i_counter < 9; i_counter++)
            {
               if (i_map[i_count][i_counter][0] > 0)
                  if ((h_processor->mem[i_map[i_count][i_counter][0]]->nibble[i_map[i_count][i_counter][1]] & i_map[i_count][i_counter][2]))
                     h_display->digit[i_count]->mask |= (1 << i_counter);
            }
         }
      }
   }

   h_processor->mode = !h_display->label[8]->state;
#else
   int i_count;
   static int c_digits [] =
   {
      DISPLAY_ZERO, DISPLAY_ONE, DISPLAY_TWO, DISPLAY_THREE, DISPLAY_FOUR, DISPLAY_FIVE, DISPLAY_SIX, DISPLAY_SEVEN,
      DISPLAY_EIGHT, DISPLAY_NINE, DISPLAY_r, DISPLAY_F, DISPLAY_o, DISPLAY_P, DISPLAY_E, DISPLAY_SPACE
   };

   for (i_count = 0; i_count < DIGITS; i_count++)
   {
      if (h_display->digit[i_count] != NULL)
      {
         if (h_processor->flags[DISPLAY_ENABLE] && h_processor->enabled)
         {
            h_display->digit[i_count]->mask = c_digits[h_processor->reg[A_REG]->nibble[REG_SIZE - 1 - i_count]];
            switch (h_processor->reg[B_REG]->nibble[REG_SIZE - 1 - i_count] & 0x07)
            {
            case 0x02:
               if (h_processor->reg[A_REG]->nibble[REG_SIZE - 1 - i_count])
                  h_display->digit[i_count]->mask = DISPLAY_MINUS;
               else
                  h_display->digit[i_count]->mask = DISPLAY_SPACE;
               break;
            case 0x01:
               h_display->digit[i_count]->mask = h_display->digit[i_count]->mask | DISPLAY_DECIMAL;
            }
         }
         else
            h_display->digit[i_count]->mask = DISPLAY_SPACE;
      }
   }
#endif
   return 1;
}
char *s_display_string(struct odisplay *h_display)
{
   int i_count, i_offset;
   size_t i_index;
   int b_alpha = 0;
   static char s_buffer[24];

   typedef struct
   {
      int  value;
      char letter;
   } pair;

   static const pair a_digits[] =
   {
      { DISPLAY_SPACE, ' ' },
      { DISPLAY_ONE,   '1' },
      { DISPLAY_TWO,   '2' },
      { DISPLAY_THREE, '3' },
      { DISPLAY_FOUR,  '4' },
      { DISPLAY_FIVE,  '5' },
      { DISPLAY_SIX,   '6' },
      { DISPLAY_SEVEN, '7' },
      { DISPLAY_EIGHT, '8' },
      { DISPLAY_NINE,  '9' },
      { DISPLAY_ZERO,  '0' },
      { DISPLAY_MINUS, '-' }
   };

#if defined(HP10c) || defined(HP11c) || defined(HP12c) || defined(HP15c) || defined(HP16c)
   static const pair a_letters[] =
   {
      { DISPLAY_R,     'r' },
      { DISPLAY_U,     'u' },
      { DISPLAY_N,     'n' },
      { DISPLAY_I,     'i' },
      { DISPLAY_G,     'g' },
      { DISPLAY_P,     'P' },
      { DISPLAY_E,     'E' },
      { DISPLAY_F,     'F' },
      { DISPLAY_r,     'r' },
      { DISPLAY_o,     'o' }
   };
#else
   static const pair a_letters[] =
   {
      { DISPLAY_r,     'r' },
      { DISPLAY_c,     'c' },
      { DISPLAY_C,     'C' },
      { DISPLAY_o,     'o' },
      { DISPLAY_d,     'd' },
      { DISPLAY_P,     'P' },
      { DISPLAY_E,     'E' },
      { DISPLAY_F,     'F' }
   };
#endif
   static const pair a_special[] =
   {
      { DISPLAY_DECIMAL, '.' },
      { DISPLAY_COMMA,   ',' },
      { DISPLAY_COLON,   ':' }
   };

   i_offset = 0;
   for (i_count = 0; i_count < DIGITS; i_count++)
   {
      s_buffer[i_offset] = ' ';
      if (h_display->digit[i_count] != NULL)
      {
         for (i_index = 0; i_index < (sizeof(a_letters) / sizeof(a_letters[0])); i_index++)
         {
            if ((h_display->digit[i_count]->mask & 0x7f) == a_letters[i_index].value)
            {
               if (a_letters[i_index].letter == 'i') b_alpha = 1;
               s_buffer[i_offset] = a_letters[i_index].letter;
               break;
            }
         }
         if (!b_alpha)
            for (i_index = 0; i_index < (sizeof(a_digits) / sizeof(a_digits[0])); i_index++)
            {
               if ((h_display->digit[i_count]->mask & 0x7f) == a_digits[i_index].value)
               {
                  s_buffer[i_offset] = a_digits[i_index].letter;
                  break;
               }
            }

         for (i_index = 0; i_index < (sizeof(a_special) / sizeof(a_special[0])); i_index++)
         {
            if ((h_display->digit[i_count]->mask & 0x0380) == a_special[i_index].value)
            {
               if (h_display->digit[i_count]->mask != a_special[i_index].value) i_offset++;
               s_buffer[i_offset] = a_special[i_index].letter;
               break;
            }
         }
         i_offset++;
      }
   }
   s_buffer[i_offset] = '\0';
   return s_buffer;
}
