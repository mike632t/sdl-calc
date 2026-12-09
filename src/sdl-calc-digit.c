/*
 * sdl-calc-digit.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * 7 segment display digit functions.
 *
 * Contains  the  functions needed to create and display  a  seven  segment
 * digit element based on the mask value.
 *
 *    "1" = 0x30     " " = 0x00
 *    "2" = 0x6d     "-" = 0x40
 *    "3" = 0x79     "." = 0x80
 *    "4" = 0x72     "," = 0x100
 *    "5" = 0x5b     ":" = 0x200
 *    "6" = 0x5f
 *    "7" = 0x31     "E" = 0x4f
 *    "8" = 0x7f     "P" = 0x67
 *    "9" = 0x73     "r" = 0x44
 *    "0" = 0x3f     "o" = 0x5c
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
 * 16 Jul 13         - Draws a 7 segment display based on mask - MT
 * 18 Jul 13         - Added decimal point and comma (using shading) - MT
 *                   - Reversed  the order of the segments in the bit mask,
 *                     segment A is now bit 1, and segment G bit 7 - MT
 * 19 Jul 13         - Added  shading  to the display segments and  reduced
 *                     the  number  times the foreground colour is  set  by
 *                     drawing all the background elements for each segment
 *                     before filling in the foreground - MT
 * 15 Dec 18         - Changed debug macro and added an error macro - MT
 * 08 Aug 21         - Tidied up spelling errors in the comments - MT
 * 03 Jan 21         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 08 Feb 22         - Include header for labels - MT
 * 14 Oct 23         - Don't draw a separate background behind digits on an
 *                     ARM  based system (unless it is an Apple) as the new
 *                     Wayand compositor's performance on a Raspberry Pi is
 *                     far too slow even on a Pi 4 - MT
 *                   - Changed the way the code tests to see if it is being
 *                     built on an ARM processor to make it compatible with
 *                     both tcc and clang - MT
 * 25 Feb 24         - Modified the display to show the background for each
 *                     digit for all processor types - MT
 *                   - Does not attempt draw a separate background for each
 *                     digit on alpha based systems processors - MT
 * 03 Mar 24         - Updated error handling (now passes the  error number
 *                     to the error handler) - MT
 * 09 Apr 24         - Finally renamed x11-calc-segment to the more correct
 *                     x11-calc-digit - MT
 * 23 Apr 24         - Separated out prototypes for error handlers - MT
 * 24 Jun 25         - Debug messages go to stdout - MT
 *  3 Aug 25         - Temporarily  changed to draw the background to  each
 *                     segment on all systems for testing - MT
 * 14 Sep 25         - HP55 now displays the timer using colons to seperate
 *                     hours, minutes and seconds - MT
 * 01 Nov 25         - Added cards - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 
 *
 * TO DO :           - Optimise drawing of display digits.
 ^
 */

#define NAME           "sdl-calc-digit"
#define BUILD          "0021"
#define DATE           "07 Dec 26"
#define AUTHOR         "MT"

#include <errno.h>

#include <stdio.h>
#include <stdlib.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"

#include "sdl-calc-switch.h"
#include "sdl-calc-button.h"
#include "sdl-calc-label.h"
#include "sdl-calc-card.h"
#include "sdl-calc-digit.h"

#include "sdl-calc-colour.h"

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

struct odigit *h_digit_create(int i_index, int i_mask, int i_left, int i_top,
   int i_width, int i_height, unsigned int i_foreground, unsigned int i_background)
{
   struct odigit *h_digit;

   if ((h_digit = malloc(sizeof(*h_digit))) == NULL)
      v_error(errno, h_err_memmory_alloc, __FILE__, __LINE__);

   h_digit->index = i_index;
   h_digit->mask = i_mask;

   h_digit->digit_position.x = i_left;
   h_digit->digit_position.y = i_top;
   h_digit->digit_position.w = i_width;
   h_digit->digit_position.h = i_height;

   h_digit->foreground = i_foreground;
   h_digit->background = i_background;

   h_digit->digit_geometry = h_digit->digit_position;

   return h_digit;
}

int i_digit_resize(struct odigit *h_digit, float f_scale)
{
   h_digit->digit_position.x = h_digit->digit_geometry.x * f_scale;
   h_digit->digit_position.y = h_digit->digit_geometry.y * f_scale;
   h_digit->digit_position.w = h_digit->digit_geometry.w * f_scale;
   h_digit->digit_position.h = h_digit->digit_geometry.h * f_scale;

   return 0;
}

int i_digit_draw(SDL_Renderer *h_renderer, struct odigit *h_digit)
{
   int i_left, i_right, i_upper, i_lower;
   int i_offset;
   SDL_Rect o_rect;
#if defined(HP10) || defined(HP67) || defined(HP35) || defined(HP80) || defined(HP45) || defined(HP70) || defined(HP55)
   int i_middle;
#endif

   if (!h_digit) return 0;

   i_upper = h_digit->digit_position.h / 4;
   i_lower = h_digit->digit_position.y + h_digit->digit_position.h - i_upper;
   i_upper = h_digit->digit_position.y + i_upper;
   i_offset = i_upper + (i_lower - i_upper) / 2;
   i_left = h_digit->digit_position.x + 2;
#if defined(HP10) || defined(HP67) || defined(HP35) || defined(HP80) || defined(HP45) || defined(HP70) || defined(HP55)
   i_right = h_digit->digit_position.x + h_digit->digit_position.w - 2;
   i_middle = i_left + ((i_right - i_left) / 2);
#else
   i_right = h_digit->digit_position.x + h_digit->digit_position.w - 7;
#endif

   /* Draw the display digit background */
   v_set_colour(h_renderer, h_digit->background);
   SDL_RenderFillRect(h_renderer, &h_digit->digit_position);
   SDL_RenderDrawRect(h_renderer, &h_digit->digit_position);

   /* Fill in the shaded glow for each active display segment */
   v_set_colour(h_renderer, i_shade(h_digit->foreground));

   if (h_digit->mask & SEG_A)
   {
      SDL_RenderDrawLine(h_renderer, i_left, i_upper, i_right, i_upper);
      o_rect = (SDL_Rect){ i_left + 1, i_upper - 1, i_right - i_left - 1, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_B)
   {
      SDL_RenderDrawLine(h_renderer, i_left, i_upper, i_left, i_offset);
      o_rect = (SDL_Rect){ i_left - 1, i_upper + 1, 3, i_offset - i_upper - 1 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_C)
   {
      SDL_RenderDrawLine(h_renderer, i_left, i_offset, i_left, i_lower);
      o_rect = (SDL_Rect){ i_left - 1, i_offset + 1, 3, i_lower - i_offset - 1 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_D)
   {
      SDL_RenderDrawLine(h_renderer, i_left, i_lower, i_right, i_lower);
      o_rect = (SDL_Rect){ i_left + 1, i_lower - 1, i_right - i_left - 1, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_E)
   {
      SDL_RenderDrawLine(h_renderer, i_right, i_lower, i_right, i_offset);
      o_rect = (SDL_Rect){ i_right - 1, i_offset + 1, 3, i_lower - i_offset - 1 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_F)
   {
      SDL_RenderDrawLine(h_renderer, i_right, i_offset, i_right, i_upper);
      o_rect = (SDL_Rect){ i_right - 1, i_upper + 1, 3, i_offset - i_upper - 1 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_G)
   {
      SDL_RenderDrawLine(h_renderer, i_left, i_offset, i_right, i_offset);
      o_rect = (SDL_Rect){ i_left + 1, i_offset - 1, i_right - i_left - 1, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }

#if defined(HP10) || defined(HP67) || defined(HP35) || defined(HP80) || defined(HP45) || defined(HP70) || defined(HP55)
   if (h_digit->mask & SEG_DECIMAL)
   {
      o_rect = (SDL_Rect){ i_middle - 1, (i_upper + 3 * (i_lower - i_upper) / 4) - 1, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_COLON)
   {
      o_rect = (SDL_Rect){ i_middle - 1, (i_upper + 1 * (i_lower - i_upper) / 4) - 1, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
      o_rect = (SDL_Rect){ i_middle - 1, (i_upper + 3 * (i_lower - i_upper) / 4) - 1, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
#else
   if (h_digit->mask & SEG_DECIMAL)
   {
      o_rect = (SDL_Rect){ i_right + 3, i_lower - 1, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
   if (h_digit->mask & SEG_COMMA)
   {
      o_rect = (SDL_Rect){ i_right + 3, i_lower - 1, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
      SDL_RenderDrawPoint(h_renderer, i_right + 3, i_lower + 2);
   }
   if (h_digit->mask & SEG_COLON)
   {
      o_rect = (SDL_Rect){ i_right + 3, i_offset - 4, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
      o_rect = (SDL_Rect){ i_right + 3, i_offset + 2, 3, 3 };
      SDL_RenderFillRect(h_renderer, &o_rect);
   }
#endif

   /* Draw the bright foreground segment cores */
   v_set_colour(h_renderer, h_digit->foreground);
   if (h_digit->mask & SEG_A)
      SDL_RenderDrawLine(h_renderer, i_left + 1, i_upper, i_right - 1, i_upper);
   if (h_digit->mask & SEG_B)
      SDL_RenderDrawLine(h_renderer, i_left, i_upper + 1, i_left, i_offset - 1);
   if (h_digit->mask & SEG_C)
      SDL_RenderDrawLine(h_renderer, i_left, i_offset + 1, i_left, i_lower - 1);
   if (h_digit->mask & SEG_D)
      SDL_RenderDrawLine(h_renderer, i_left + 1, i_lower, i_right - 1, i_lower);
   if (h_digit->mask & SEG_E)
      SDL_RenderDrawLine(h_renderer, i_right, i_lower - 1, i_right, i_offset + 1);
   if (h_digit->mask & SEG_F)
      SDL_RenderDrawLine(h_renderer, i_right, i_offset - 1, i_right, i_upper + 1);
   if (h_digit->mask & SEG_G)
      SDL_RenderDrawLine(h_renderer, i_left + 1, i_offset, i_right - 1, i_offset);

#if defined(HP10) || defined(HP67) || defined(HP35) || defined(HP80) || defined(HP45) || defined(HP70) || defined(HP55)
   if (h_digit->mask & SEG_DECIMAL)
   {
      SDL_RenderDrawLine(h_renderer, i_middle, (i_upper + 3 * (i_lower - i_upper) / 4) - 1, i_middle, (i_upper + 3 * (i_lower - i_upper) / 4) + 1);
      SDL_RenderDrawLine(h_renderer, i_middle - 1, (i_upper + 3 * (i_lower - i_upper) / 4), i_middle + 1, (i_upper + 3 * (i_lower - i_upper) / 4));
   }
   if (h_digit->mask & SEG_COLON)
   {
      SDL_RenderDrawLine(h_renderer, i_middle, (i_upper + 1 * (i_lower - i_upper) / 4) - 1, i_middle, (i_upper + 1 * (i_lower - i_upper) / 4) + 1);
      SDL_RenderDrawLine(h_renderer, i_middle - 1, (i_upper + 1 * (i_lower - i_upper) / 4), i_middle + 1, (i_upper + 1 * (i_lower - i_upper) / 4));
      SDL_RenderDrawLine(h_renderer, i_middle, (i_upper + 3 * (i_lower - i_upper) / 4) - 1, i_middle, (i_upper + 3 * (i_lower - i_upper) / 4) + 1);
      SDL_RenderDrawLine(h_renderer, i_middle - 1, (i_upper + 3 * (i_lower - i_upper) / 4), i_middle + 1, (i_upper + 3 * (i_lower - i_upper) / 4));
   }
#else
   if (h_digit->mask & SEG_DECIMAL)
   {
      SDL_RenderDrawLine(h_renderer, i_right + 3, i_lower, i_right + 5, i_lower);
      SDL_RenderDrawLine(h_renderer, i_right + 4, i_lower - 1, i_right + 4, i_lower + 1);
   }
   if (h_digit->mask & SEG_COMMA)
   {
      SDL_RenderDrawLine(h_renderer, i_right + 3, i_lower, i_right + 5, i_lower);
      SDL_RenderDrawLine(h_renderer, i_right + 4, i_lower - 1, i_right + 4, i_lower + 1);
      SDL_RenderDrawLine(h_renderer, i_right + 3, i_lower + 3, i_right + 4, i_lower + 3);
      SDL_RenderDrawLine(h_renderer, i_right + 2, i_lower + 4, i_right + 3, i_lower + 4);
   }
   if (h_digit->mask & SEG_COLON)
   {
      SDL_RenderDrawLine(h_renderer, i_right + 3, i_offset - 3, i_right + 5, i_offset - 3);
      SDL_RenderDrawLine(h_renderer, i_right + 4, i_offset - 4, i_right + 4, i_offset - 2);
      SDL_RenderDrawLine(h_renderer, i_right + 3, i_offset + 3, i_right + 5, i_offset + 3);
      SDL_RenderDrawLine(h_renderer, i_right + 4, i_offset + 4, i_right + 4, i_offset + 2);
   }
#endif

   return 1;
}
