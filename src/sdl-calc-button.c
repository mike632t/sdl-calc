/*
 * sdl-calc-button.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * Button functions.
 *
 * Implements  the  routines needed to create the data structures  used  to
 * hold the properties and the functions needed to create, draw, and  check
 * if a button has been clicked.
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
 * 03 Jul 13         - Initial version with new button style - MT
 * 04 Jul 13         - Optimised the number of drawing operations - MT
 * 07 Jul 13         - Tuned position of font - MT
 * 14 Jul 13         - Flush X buffer each time button is drawn - MT
 * 15 Dec 18         - Changed debug macro and added an error macro - MT
 * 08 Aug 21         - Tidied up spelling errors in the comments - MT
 * 30 Sep 21         - Added the additional properties for the label colour
 *                     and label function colour - MT
 * 10 Oct 21         - Allow use of NULL pointers - MT
 * 23 Nov 21         - Added an additional parameter to allow the alternate
 *                     function text to be defined (can't draw it yet) - MT
 * 25 Nov 21         - Can now draw the alternate function text next to the
 *                     function text if it exists - MT
 * 06 Dec 21         - Put the alternate function labels below the key when
 *                     compiling the HP67 simulation - MT
 *                   - Label text colour now explicitly defined to allow it
 *                     to be different from the main text colour- MT
 * 24 Dec 21         - Added the ability for selected models to use a flat
 *                     button style - MT
 * 03 Jan 21         - Changed debug() macro so that debug code is executed
 *                     when DEBUG is defined (doesn't need to be true) - MT
 * 09 Feb 22         - Positions the function text based on the button size
 *                     when drawing it underneath button (instead of  using
 *                     the row height, which does not work when the spacing
 *                     between rows is increased) - MT
 * 12 Feb 22         - Added a style property, currently used to allow flat
 *                     buttons to be drawn - MT
 * 26 Nov 22         - Added support for the original HP10 - MT
 * 24 Feb 24         - Do not need to include "x11-font.h" - MT
 * 03 Mar 24         - Updated error handling (now passes the  error number
 *                     to the error handler) - MT
 * 25 Mar 24         - If the button is pressed the text now moves down one
 *                     pixel if using the classic button style, not up like
 *                     the later models - MT
 * 13 Apr 24         - Uses the key height to draw a button with horizontal
 *                     dividing line in the same place regardless of aspect
 *                     ratio - MT
 * 23 Apr 24         - Separated out prototypes for error handlers - MT
 * 16 Jun 25         - Tidied up comments - MT
 * 01 Nov 25         - Added cards - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 
 *
 * To Do             - Add a new style to handle the type of button used by
 *                     the classic series.
 */

#define NAME           "sdl-calc-button"
#define BUILD          "0025"
#define DATE           "07 Dec 26"
#define AUTHOR         "MT"

#include <errno.h>     /* errno */

#include <string.h>    /* strlen(), etc. */
#include <stdio.h>     /* fprintf(), etc. */
#include <stdlib.h>    /* malloc(), etc. */

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"

#include "sdl-calc-card.h"
#include "sdl-calc-font.h"
#include "sdl-calc-label.h"
#include "sdl-calc-switch.h"
#include "sdl-calc-button.h"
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

/* button_key_pressed (button, key) */

struct obutton *h_button_key_pressed(struct obutton *h_button, char c_key)
{
   if (h_button != NULL)
   {
      if (h_button->key != '\000')
      {
         if (c_key == h_button->key)
            return h_button;
      }
   }
   return NULL;
}

/* button_pressed (button, x, y) */

struct obutton *h_button_pressed(struct obutton *h_button, int i_xpos, int i_ypos)
{
   int i_indent, i_extent, i_upper, i_lower;

   if (h_button != NULL)
   {
      i_indent = h_button->button_position.x;
      i_extent = h_button->button_position.x + h_button->button_position.w;
      i_upper = h_button->button_position.y;
      i_lower = h_button->button_position.y + h_button->button_position.h;

      if (((i_xpos > i_indent) && (i_xpos < i_extent)) &&
          ((i_ypos > i_upper) && (i_ypos < i_lower)))
      {
         return h_button;
      }
   }
   return NULL;
}

/* button_create (index, key, text, label ,label, font, function_font,
 *                label_font, left, top, width, height,
 *                state, colour)
 */
 
struct obutton *h_button_create(int i_index, char c_key,
   char *s_text, char *s_function, char *s_alternate, char *s_label,
   TTF_Font *h_normal_font, TTF_Font *h_shift_font, TTF_Font *h_label_font,
   int i_left, int i_top, int i_width, int i_height,
   int i_state, int i_style,
   unsigned int i_colour, unsigned int i_function_colour,
   unsigned int i_shifted_colour, unsigned int i_label_colour)
{
   struct obutton *h_button;  /* Ponter to button. */

   if ((h_button = malloc(sizeof(*h_button))) == NULL)  /* Attempt to allocate memory for a button. */
      v_error(errno, h_err_memmory_alloc, __FILE__, __LINE__);

   h_button->index = i_index;
   h_button->key = c_key;
   h_button->text = s_text;
   h_button->function = s_function;
   h_button->alternate = s_alternate;
   h_button->label = s_label;
   h_button->text_font = h_normal_font;
   h_button->function_font = h_shift_font;
   h_button->label_font = h_label_font;

   h_button->button_position.x = i_left;
   h_button->button_position.y = i_top;
   h_button->button_position.w = i_width;
   h_button->button_position.h = i_height;

   h_button->button_geometry = h_button->button_position;  /* Save position */

   h_button->state = i_state;
   h_button->style = i_style;
   h_button->colour = i_colour;
   h_button->function_colour = i_function_colour;
   h_button->shifted_colour = i_shifted_colour;
   h_button->label_colour = i_label_colour;
   return h_button;
}

/*
 * button_resize (display, scale)
 *
 * Resize button based on original geometery
 *
 */

int i_button_resize(struct obutton *h_button, float f_scale)
{
   h_button->button_position.x = h_button->button_geometry.x * f_scale;
   h_button->button_position.y = h_button->button_geometry.y * f_scale;
   h_button->button_position.w = h_button->button_geometry.w * f_scale;
   h_button->button_position.h = h_button->button_geometry.h * f_scale;

   return 0;
}

/* button_draw (display, window, screen, button) */

int i_button_draw(SDL_Renderer *h_renderer, struct obutton *h_button)
{
   int i_indent, i_extent, i_upper, i_lower;
   int i_offset;
   unsigned int i_txt_colour, i_lbl_colour;
   int i_txt_asc, i_txt_desc, i_lbl_asc, i_lbl_desc;
   SDL_Rect o_rect;

   if (h_button != NULL)
   {
      i_txt_asc  = TTF_FontAscent(h_button->text_font);
      i_txt_desc = -TTF_FontDescent(h_button->text_font);
      i_lbl_asc  = TTF_FontAscent(h_button->label_font);
      i_lbl_desc = -TTF_FontDescent(h_button->label_font);

      /* Draw the button background */
      v_set_colour(h_renderer, DARK_TEXT);  /* Set button background colour - as foreground colour! */
      i_upper = h_button->button_position.y;
      i_lower = h_button->button_position.y + h_button->button_position.h - 2;
      i_indent = h_button->button_position.x + 1;
      i_extent = h_button->button_position.x + h_button->button_position.w - 2;
      SDL_RenderDrawLine(h_renderer, i_indent, h_button->button_position.y, i_extent, h_button->button_position.y);  /* Top of background */
      SDL_RenderDrawLine(h_renderer, i_indent, i_lower, i_extent, i_lower);  /* Bottom of background */
      i_upper++;
      o_rect = (SDL_Rect){ h_button->button_position.x, i_upper, h_button->button_position.w, h_button->button_position.h - 3 };  /* Fill in background */
      SDL_RenderFillRect(h_renderer, &o_rect);
      i_indent = i_indent + 2;
      i_extent = i_extent - 2;
      i_lower++;
      SDL_RenderDrawLine(h_renderer, i_indent, i_lower, i_extent, i_lower);  /* Extend bottom of background to make it look more curved */

      /* Draw the button face on the background.  */
      v_set_colour(h_renderer, h_button->colour);  /* Set the foreground colour. */
      i_lower = i_lower - 3;
      SDL_RenderDrawLine(h_renderer, i_indent, i_lower, i_extent, i_lower);  /* Bottom of button */
      i_upper = i_upper + 2;
      SDL_RenderDrawLine(h_renderer, i_indent, i_upper, i_extent, i_upper);  /* Top edge of button */
      i_indent--; i_extent++; i_upper++; i_lower--;
      o_rect = (SDL_Rect){ i_indent, i_upper, h_button->button_position.w - 4, h_button->button_position.h - 8 };
      SDL_RenderFillRect(h_renderer, &o_rect);  /* Fill in button face */
      i_lower = i_lower + 2;
      SDL_RenderDrawLine(h_renderer, i_indent + 3, i_lower, i_extent - 3, i_lower);  /* Extra padding at bottom of button intended to make it look more curved */

      /* Select appropriate colour for high-light (or low-light) depending on button state. */
      if (h_button->state)  /* Set the foreground colour to darker tint of the base colour. */
      {
         if (((h_button->colour & 0xff) + (h_button->colour >> 8 & 0xff) + (h_button->colour >> 16 & 0xff)) > 384)
            v_set_colour(h_renderer, i_shade(h_button->colour));
      }
      else  /* Set the foreground colour to lighter tint of the base colour. */
         v_set_colour(h_renderer, i_tint(h_button->colour));

      SDL_RenderDrawLine(h_renderer, i_indent, i_lower - 2, i_indent, i_upper);  /* Left hand highlight */
      i_indent++; i_extent--; i_upper--;
      SDL_RenderDrawLine(h_renderer, i_indent, i_upper, i_extent, i_upper);  /* Top highlight */

      v_set_colour(h_renderer, i_tint(h_button->colour));  /* Set the foreground colour to lighter tint of the base colour. */

      if (h_button->style == 0)
      {
         i_offset = h_button->button_position.y + 2 + (h_button->button_position.h - (KEY_HEIGHT / 2 * h_button->button_position.h / h_button->button_geometry.h));
         i_upper = i_upper + (1 + i_offset - i_upper + i_txt_asc + i_txt_desc) / 2 - i_txt_desc;
      }
      else
      {
         i_offset = h_button->button_position.y + 2 + h_button->button_position.h / 2;  /* Find middle of button. */
         i_upper = i_offset + (i_txt_asc + i_txt_desc) / 2 - i_txt_desc - 2;  /* Find vertical position of text */
      }
      i_lower = i_offset + (i_lower - i_offset + i_lbl_asc + i_lbl_desc) / 2 - i_lbl_desc;

      if (h_button->style == 0)
      {
         if (h_button->state)  /* Is the button pressed? */
         {
            i_offset--;
            i_upper--;
         }
         else
            i_lower++;
      }
      else
      {
         if (h_button->state)  /* Is the button pressed? */
            i_lower++;
         else
         {
            i_offset--;
            i_upper--;
         }
      }

      if (h_button->style == 0)
         SDL_RenderDrawLine(h_renderer, i_indent, i_offset, i_extent, i_offset);  /* Horizontal highlight. */

      /* Set text foreground colour based on the the brightness of the button colour and font. */
      if (((h_button->colour & 0xff) + (h_button->colour >> 8 & 0xff) + (h_button->colour >> 16 & 0xff)) > 384)
         i_txt_colour = DARK_TEXT;
      else
         i_txt_colour = LIGHT_TEXT;

      if (h_button->button_position.w < h_button->button_position.h)
      {
         size_t i_count;               /* Character index. */
         int i_minx, i_maxx;           /* Horizontal glyph bounds. */
         int i_miny, i_maxy;           /* Vertical glyph bounds. */
         int i_adv;                    /* Glyph advance width. */
         int i_step = i_txt_asc;       /* Vertical step between stacked characters. */

         /* Measure uppercase cap height so stacked text excludes accent headroom */
         if (TTF_GlyphMetrics(h_button->text_font, 'E', &i_minx, &i_maxx, &i_miny, &i_maxy, &i_adv) == 0 && i_maxy > 0)
            i_step = i_maxy + 2;

         i_indent = 1 + h_button->button_position.x + (h_button->button_position.w - i_text_width(h_button->text_font, h_button->text, 1)) / 2;  /* Find position of the text. */
         if (strlen(h_button->text) > 1)
            i_upper = i_upper - (i_step * ((int)strlen(h_button->text) - 1)) / 2;

         for (i_count = 0; i_count < strlen(h_button->text); i_count++)
         {
            v_draw_text(h_renderer, h_button->text_font, i_txt_colour, i_indent, i_upper, &h_button->text[i_count], 1);  /* Draw the main text. */
            i_upper += i_step;
         }
      }
      else
      {
         i_indent = 1 + h_button->button_position.x + (h_button->button_position.w - i_text_width(h_button->text_font, h_button->text, strlen(h_button->text))) / 2;  /* Find position of the text. */
         v_draw_text(h_renderer, h_button->text_font, i_txt_colour, i_indent, i_upper, h_button->text, strlen(h_button->text));  /* Draw the main text. */
      }

      i_lbl_colour = strlen(h_button->alternate) ? h_button->label_colour : h_button->shifted_colour;  /* Draw label text */
      i_indent = 1 + h_button->button_position.x + (h_button->button_position.w - i_text_width(h_button->label_font, h_button->label, strlen(h_button->label))) / 2;  /* Find position of the label text */
      v_draw_text(h_renderer, h_button->label_font, i_lbl_colour, i_indent, i_lower, h_button->label, strlen(h_button->label));  /* Draw the label text */

      /* Draw function */
      v_set_colour(h_renderer, BACKGROUND);
#ifdef HP67
      o_rect = (SDL_Rect){ h_button->button_position.x - 2, h_button->button_position.y + h_button->button_position.h,
         h_button->button_position.w + 4, TTF_FontAscent(h_button->function_font) - TTF_FontDescent(h_button->function_font) + 1 };
#else
      o_rect = (SDL_Rect){ h_button->button_position.x - 2, h_button->button_position.y - (TTF_FontAscent(h_button->function_font) - TTF_FontDescent(h_button->function_font) + 1),
         h_button->button_position.w + 4, TTF_FontAscent(h_button->function_font) - TTF_FontDescent(h_button->function_font) + 1 };
#endif
      SDL_RenderFillRect(h_renderer, &o_rect);

       /* Draw function */
      if (strlen(h_button->alternate))
      {
         i_indent = 3 + h_button->button_position.x + (h_button->button_position.w / 2)
            + (i_text_width(h_button->function_font, h_button->function, strlen(h_button->function))
            + i_text_width(h_button->function_font, h_button->alternate, strlen(h_button->alternate))) / 2
            - i_text_width(h_button->function_font, h_button->alternate, strlen(h_button->alternate));  /* Find position of the alternate text. */
#ifdef HP67
         i_upper = h_button->button_position.y + h_button->button_position.h + TTF_FontAscent(h_button->function_font) + 1;  /* Draw the function text 1 pixel below button */
#else
         i_upper = h_button->button_position.y - (-TTF_FontDescent(h_button->function_font) + 1);  /* Draw the function text 1 pixel above button */
#endif
         v_draw_text(h_renderer, h_button->function_font, h_button->shifted_colour, i_indent, i_upper, h_button->alternate, strlen(h_button->alternate));  /* Draw the function text */
         i_indent = i_indent - 2 - i_text_width(h_button->function_font, h_button->function, strlen(h_button->function));  /* Find position of the function text. */
      }
      else
      {
         i_indent = 1 + h_button->button_position.x + (h_button->button_position.w - i_text_width(h_button->function_font, h_button->function, strlen(h_button->function))) / 2;  /* Find position of the function text. */
#ifdef HP67
         i_upper = h_button->button_position.y + h_button->button_position.h + TTF_FontAscent(h_button->function_font) + 1;  /* Draw the function text 1 pixel below button */
#else
         i_upper = h_button->button_position.y - (-TTF_FontDescent(h_button->function_font) + 1);  /* Draw the function text 1 pixel above button */
#endif
      }
      v_draw_text(h_renderer, h_button->function_font, h_button->function_colour, i_indent, i_upper, h_button->function, strlen(h_button->function));  /* Draw the function text */
   }
   return 1;
}
