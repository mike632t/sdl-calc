/*
 * x11-calc-switch.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * Defines the routines and data structures used to draw switches.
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
 * 29 Sep 20         - Initial version - MT
 * 10 Oct 21         - Allow use of NULL pointers - MT
 * 03 Jan 21         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 21 Oct 23         - Updated  switch  parameters to accommodate  a  three
 *                     position switch - MT
 * 22 Oct 23         - Added method to update state when clicked - MT
 * 23 Oct 23         - Added code to draw three position switches - MT
 * 24 Feb 24         - Do not need to include "x11-font.h" - MT
 * 03 Mar 24         - Updated error handling (now passes the  error number
 *                     to the error handler) - MT
 * 29 Mar 24         - Fixed  compiler 'variable may be used uninitialised'
 *                     warnings - MT
 * 23 Apr 24         - Separated out prototypes for error handlers - MT
 *                   - Removed unnecessary includes - MT
 * 20 May 25         - Tidied up data structure definitions - MT
 * 07 Jul 25         - Corrected some spellings - MT
 * 12 Sep 25         - Changed switch state to an integer - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 *
 */

#define NAME           "sdl-calc-switch"
#define BUILD          "0015"
#define DATE           "07 Dec 25"
#define AUTHOR         "MT"

#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"
#include "sdl-calc-font.h"
#include "sdl-calc-colour.h"
#include "sdl-calc-switch.h"

#include "gcc-debug.h"

struct oswitch *h_switch_pressed(struct oswitch *h_switch, int i_xpos, int i_ypos)
{
   int i_indent, i_extent, i_upper, i_lower;

   if (h_switch != NULL)
   {
      i_indent = h_switch->switch_position.x;
      i_extent = h_switch->switch_position.x + h_switch->switch_position.w;
      i_upper = h_switch->switch_position.y;
      i_lower = h_switch->switch_position.y + h_switch->switch_position.h;

      if (((i_xpos > i_indent) && (i_xpos < i_extent)) &&
          ((i_ypos > i_upper) && (i_ypos < i_lower)))
         return h_switch;
   }
   return NULL;
}

struct oswitch *h_switch_create(int i_index, char *s_on, char *s_mid, char *s_off,
   TTF_Font *h_normal_font,
   int i_left, int i_top, int i_width, int i_height, int i_state,
   unsigned int i_colour, unsigned int i_alternate_colour)
{
   struct oswitch *h_switch;

   if ((h_switch = malloc(sizeof(*h_switch))) == NULL)
      v_error(errno, h_err_memmory_alloc, __FILE__, __LINE__);

   h_switch->index = i_index;
   h_switch->on = s_on;
   h_switch->mid = s_mid;
   h_switch->off = s_off;
   h_switch->text_font = h_normal_font;

   h_switch->switch_position.x = i_left;
   h_switch->switch_position.y = i_top;
   h_switch->switch_position.w = i_width;
   h_switch->switch_position.h = i_height;

   h_switch->switch_geometry = h_switch->switch_position;

   h_switch->state = i_state;
   h_switch->colour = i_colour;
   h_switch->alternate_colour = i_alternate_colour;
   return h_switch;
}

int i_switch_resize(struct oswitch *h_switch, float f_scale)
{
   h_switch->switch_position.x = h_switch->switch_geometry.x * f_scale;
   h_switch->switch_position.y = h_switch->switch_geometry.y * f_scale;
   h_switch->switch_position.w = h_switch->switch_geometry.w * f_scale;
   h_switch->switch_position.h = h_switch->switch_geometry.h * f_scale;
   return 1;
}

int i_switch_draw(SDL_Renderer *h_renderer, struct oswitch *h_switch)
{
   int i_indent, i_upper;
   int i_on_colour, i_mid_colour, i_off_colour;
   int i_ascent, i_descent;

   if (h_switch != NULL)
   {
      SDL_SetRenderDrawColor(h_renderer, (BACKGROUND >> 16) & 0xff, (BACKGROUND >> 8) & 0xff, BACKGROUND & 0xff, 255);
      SDL_RenderFillRect(h_renderer, &h_switch->switch_position);

      i_on_colour = h_switch->colour;
      i_mid_colour = h_switch->alternate_colour;
      i_off_colour = h_switch->alternate_colour;
      i_ascent = TTF_FontAscent(h_switch->text_font);
      i_descent = TTF_FontDescent(h_switch->text_font);

      if ((h_switch->mid != NULL) && (h_switch->mid[0] != '\0'))
      {
         i_upper = h_switch->switch_position.y + i_ascent + (h_switch->switch_position.h / 2 - (i_ascent - i_descent)) / 2;
         switch (h_switch->state)
         {
            case 0:
               i_on_colour = h_switch->colour;
               i_mid_colour = h_switch->alternate_colour;
               i_off_colour = h_switch->alternate_colour;
               break;
            case 1:
            case 3:
               i_on_colour = h_switch->alternate_colour;
               i_mid_colour = h_switch->colour;
               i_off_colour = h_switch->alternate_colour;
               break;
            case 2:
               i_on_colour = h_switch->alternate_colour;
               i_mid_colour = h_switch->alternate_colour;
               i_off_colour = h_switch->colour;
               break;
         }
      }
      else
      {
         i_upper = h_switch->switch_position.y + i_ascent + (h_switch->switch_position.h - (i_ascent - i_descent)) / 2;
         switch (h_switch->state)
         {
            case 0:
               i_on_colour = h_switch->colour;
               i_mid_colour = h_switch->alternate_colour;
               i_off_colour = h_switch->alternate_colour;
               break;
            default:
               i_on_colour = h_switch->alternate_colour;
               i_mid_colour = h_switch->alternate_colour;
               i_off_colour = h_switch->colour;
               break;
         }
      }

      i_indent = 1 + h_switch->switch_position.x + ((h_switch->switch_position.w / 2) - i_text_width(h_switch->text_font, h_switch->on, strlen(h_switch->on))) / 2;
      v_draw_text(h_renderer, h_switch->text_font, i_on_colour, i_indent, i_upper, h_switch->on, strlen(h_switch->on));

      i_indent = 1 + h_switch->switch_position.x + (h_switch->switch_position.w / 2) + ((h_switch->switch_position.w / 2) - i_text_width(h_switch->text_font, h_switch->on, strlen(h_switch->on))) / 2;
      v_draw_text(h_renderer, h_switch->text_font, i_off_colour, i_indent, i_upper, h_switch->off, strlen(h_switch->off));

      if ((h_switch->mid != NULL) && (h_switch->mid[0] != '\0'))
      {
         i_indent = h_switch->switch_position.x + h_switch->switch_position.w / 2 - i_text_width(h_switch->text_font, h_switch->mid, strlen(h_switch->mid)) / 2;
         i_upper = i_upper + (i_ascent - i_descent);
         v_draw_text(h_renderer, h_switch->text_font, i_mid_colour, i_indent, i_upper, h_switch->mid, strlen(h_switch->mid));
      }
   }
   return 1;
}

int i_switch_click(struct oswitch *h_switch)
{
   if (h_switch != NULL)
   {
      if ((h_switch->mid != NULL) && (h_switch->mid[0] != '\0'))
      {
         h_switch->state++;
         if (h_switch->state > 3) h_switch->state = 0;
      }
      else
         h_switch->state = !(h_switch->state);
      return h_switch->state;
   }
   return 0;
}
