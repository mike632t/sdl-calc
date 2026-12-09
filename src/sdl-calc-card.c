/*
 * x11-calc-card.c - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2025   MT
 *
 * Card functions (not including read record).
 *
 * Contains  the  functions needed to create a card object and render it.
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
 * 31 Oct 25   0.1   - Initial version - MT
 * 08 Nov 25         - Added function labels - MT
 *                   - Modified  names  of colour properties and added  two
 *                     more to store the default colours - MT
 *                   - Added  card_reset() to restore the  default  colours
 *                     and reset label text - MT
 *                   - Fixed resize() - MT
 * 09 Nov 25         - Removed redundant linked list routines - MT
 * 11 Nov 25         - Tidied up layout - MT
 * 12 Nov 25         - Use a label to display program name - MT
 *                   - Allow colour of all labels to be modified - MT
 * 14 Nov 25         - Added a buffer register - MT
 * 07 Dec 25         - Fixed regression bug affecting card colours - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 *
 * To Do             - Use  a  label to display the file name (allows  each
 *                     model some control over the position and style).
 *
 */

#define NAME           "x11-calc-card"
#define BUILD          "0012"
#define DATE           "07 Dec 2026"
#define AUTHOR         "MT"

#include <errno.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "sdl-calc-messages.h"
#include "sdl-calc-errors.h"

#include "sdl-calc-font.h"
#include "sdl-calc-label.h"
#include "sdl-calc-switch.h"
#include "sdl-calc-button.h"
#include "sdl-calc-card.h"
#include "sdl-calc-cpu.h"

#include "gcc-debug.h"


#if defined(HP67)
struct ocard *h_card_create(int i_index, TTF_Font *h_font, int i_left, int i_top, int i_width, int i_height,
   unsigned int i_colour, unsigned int i_label_colour, unsigned int i_function_colour, int i_state)
{
   struct ocard *h_card;
   int i_count;

   if ((h_card = malloc(sizeof(*h_card))) == NULL)
      v_error(errno, h_err_memmory_alloc, __FILE__, __LINE__);
   h_card->index = i_index;
   h_card->file = NULL;
   h_card->filename = NULL;
   h_card->records = 0;
   h_card->buffer = h_register_create(-9);
   h_card->font = h_font;
   h_card->position.x = i_left;
   h_card->position.y = i_top;
   h_card->position.w = i_width;
   h_card->position.h = i_height;

   h_card->geometry = h_card->position;

   for (i_count = 1; i_count < (int)(sizeof(h_card->label) / sizeof(h_card->label[0])); i_count++)
      h_card->label[i_count] = NULL;

   h_card->background = i_colour;
   h_card->foreground = i_label_colour;
   h_card->alternate = i_function_colour;
   h_card->colour = h_card->background;
   h_card->label_colour = h_card->foreground;
   h_card->function_colour = h_card->alternate;
   h_card->state = i_state;
   return h_card;
}

void i_card_reset(struct ocard *h_card)
{
   int i_label;

   h_card->colour = h_card->background;
   h_card->label_colour = h_card->foreground;
   h_card->function_colour = h_card->alternate;
   for (i_label = 0; i_label < (int)(sizeof(h_card->label) / sizeof(h_card->label[0])); i_label++)
   {
      if (h_card->label[i_label])
      {
         free(h_card->label[i_label]->text);
         if (i_label > 0) h_card->label[i_label]->text = NULL;
         h_card->label[i_label]->state = 1;
         h_card->label[i_label]->foreground = h_card->foreground;
         h_card->label[i_label]->background = h_card->background;
      }
   }
}

void i_card_resize(struct ocard *h_card, float f_scale)
{
   int i_label;

   h_card->position.x = h_card->geometry.x * f_scale;
   h_card->position.y = h_card->geometry.y * f_scale;
   h_card->position.w = h_card->geometry.w * f_scale;
   h_card->position.h = h_card->geometry.h * f_scale;

   for (i_label = 0; i_label < (int)(sizeof(h_card->label) / sizeof(h_card->label[0])); i_label++)
      if (h_card->label[i_label])
         i_label_resize(h_card->label[i_label], f_scale);
}

int i_card_draw(SDL_Renderer *h_renderer, struct ocard *h_card)
{
   int i_count;

   if (h_card != NULL)
   {
      if (h_card->state)
      {
         SDL_SetRenderDrawColor(h_renderer,
            (h_card->colour >> 16) & 0xff,
            (h_card->colour >> 8) & 0xff,
            h_card->colour & 0xff,
            255);
         SDL_RenderFillRect(h_renderer, &h_card->position);
         for (i_count = 0; i_count < (int)(sizeof(h_card->label) / sizeof(h_card->label[0])); i_count++)
         {
            if (h_card->label[i_count] != NULL)
               i_label_draw(h_renderer, h_card->label[i_count]);
         }
      }
   }
   return 1;
}
#endif
