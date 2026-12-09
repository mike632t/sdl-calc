/*
 * sdl-calc-label.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * Defines the routines and data structures used to draw labels.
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
 * 03 Jan 21         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 10 Feb 22         - Added background shading and horizontal line - MT
 * 12 Mar 22         - Implemented a state property allowing the appearance
 *                     of the label to be changed (hidden, or no line) - MT
 * 24 Feb 24         - Do not need to include "x11-font.h" - MT
 * 03 Mar 24         - Updated error handling (now passes the  error number
 *                     to the error handler) - MT
 * 22 Apr 24         - Shortened long lines - MT
 * 23 Apr 24         - Separated out prototypes for error handlers - MT
 *                   - Removed unnecessary includes - MT
 * 27 Oct 26         - Always  fills in the background (allowing a label to
 *                     be hidden by disabling it) - NT
 *                   - Allow use of NULL string - MT
 * 28 Oct 25         - Added alignment and text attributes - MT
 * 31 Oct 25         - Tidied up label properties - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 *
 * TO DO:            - Implement ability to align text in a label using the
 *                     style property to modify the position and appearance
 *                     of the text.
 *
 */

#define NAME           "x11-calc-label"
#define BUILD          "0014"
#define DATE           "07 Dec 26"
#define AUTHOR         "MT"

#include <errno.h>     /* errno */

#include <string.h>    /* strlen(), etc */
#include <stdio.h>     /* fprintf(), etc */
#include <stdlib.h>    /* malloc(), etc */

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"

#include "sdl-calc-font.h"  /* Needed by sdl-calc-label */
#include "sdl-calc-label.h"
#include "sdl-calc-switch.h"
#include "sdl-calc-button.h"

#include "gcc-debug.h"

static void v_set_colour(SDL_Renderer *h_renderer, unsigned int i_colour)
{
   SDL_SetRenderDrawColor(h_renderer,
      (i_colour >> 16) & 0xff,
      (i_colour >> 8) & 0xff,
      i_colour & 0xff,
      255);
}

/* label_pressed(label, x, y) */

struct olabel *h_label_pressed(struct olabel *h_label, int i_xcordinate, int i_ycordinate)
{
   int i_indent, i_extent, i_upper, i_lower;

   if (h_label == NULL) return NULL;
   i_indent = h_label->position.x;
   i_extent = h_label->position.x + h_label->position.w;
   i_upper = h_label->position.y;
   i_lower = h_label->position.y + h_label->position.h;

   if (((i_xcordinate > i_indent) && (i_xcordinate < i_extent)) &&
       ((i_ycordinate > i_upper) && (i_ycordinate < i_lower)))
      return h_label;
   return NULL;
}

/* label_create (index, text, font, left, top, width, height, colour) */

struct olabel *h_label_create(int i_index, char *s_text, TTF_Font *h_font,
   int i_left, int i_top, int i_width, int i_height,
   unsigned int i_foreground, unsigned int i_background, int i_alignment,
   int i_attributes, int i_state)
{
   struct olabel *h_label;  /* Pointer to label */

   if ((h_label = malloc(sizeof(*h_label))) == NULL)  /* Attempt to allocate memory for a label */
      v_error(errno, h_err_memmory_alloc, __FILE__, __LINE__);

   h_label->index = i_index;
   h_label->text = s_text;
   h_label->font = h_font;
   h_label->position.x = i_left;
   h_label->position.y = i_top;
   h_label->position.w = i_width;
   h_label->position.h = i_height;

   h_label->geometry = h_label->position;  /* Save position */

   h_label->foreground = i_foreground;
   h_label->background = i_background;
   h_label->attributes = i_attributes;
   h_label->alignment = i_alignment;
   h_label->state = i_state;
   return h_label;
}

/* label_resize (display, scale) */

int i_label_resize(struct olabel *h_label, float f_scale)
{
   h_label->position.x = h_label->geometry.x * f_scale;
   h_label->position.y = h_label->geometry.y * f_scale;
   h_label->position.w = h_label->geometry.w * f_scale;
   h_label->position.h = h_label->geometry.h * f_scale;

   return 0;
}

/* label_draw (display, window, screen, label) */

int i_label_draw(SDL_Renderer *h_renderer, struct olabel *h_label)
{
   int i_indent, i_upper, i_offset, i_margin = 2;
   int i_ascent, i_descent, i_tw;
   SDL_Rect o_bg;

   if (h_label != NULL)
   {
      v_set_colour(h_renderer, h_label->background);
      SDL_RenderFillRect(h_renderer, &h_label->position);  /* Always fill in label background - 'hides' labels when disabled */

      if ((h_label->state) && (h_label->text))  /* Only draw text if enabled and not blank */
      {
         i_ascent = TTF_FontAscent(h_label->font);
         i_descent = TTF_FontDescent(h_label->font);
         i_tw = i_text_width(h_label->font, h_label->text, strlen(h_label->text));

         v_set_colour(h_renderer, h_label->foreground);  /* Set the text colour */
         if (h_label->attributes)
         {
            i_offset = h_label->position.y + h_label->position.h / 2;  /* Find offset to middle of label */
            SDL_RenderDrawLine(h_renderer, h_label->position.x, i_offset,
               h_label->position.x + h_label->position.w - 2, i_offset);  /* Draw line through middle of label */
         }

         switch (h_label->alignment)
         {
            case LABEL_ALIGN_LEFT:
               i_indent = 1 + h_label->position.x + i_text_width(h_label->font, " ", 1) + i_margin;  /* Text left aligned */
               break;
            case LABEL_ALIGN_RIGHT:
               i_indent = 1 + h_label->position.x + (h_label->position.w - i_tw - i_text_width(h_label->font, " ", 1)) - i_margin;  /* Text right aligned */
               break;
            default:
               i_indent = 1 + h_label->position.x + (h_label->position.w - i_tw) / 2;  /* Text centre aligned */
         }

         i_upper = h_label->position.y + i_ascent + (h_label->position.h - (i_ascent - i_descent)) / 2;  /* Position text in middle of label */
         o_bg = (SDL_Rect){ i_indent - 3, h_label->position.y, i_tw + 5, h_label->position.h };
         v_set_colour(h_renderer, h_label->background);
         SDL_RenderFillRect(h_renderer, &o_bg);  /* Fill in label background */

         v_draw_text(h_renderer, h_label->font, h_label->foreground, i_indent, i_upper, h_label->text, strlen(h_label->text));  /* Draw the text */
      }
   }
   return 1;
}
