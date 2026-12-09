/*
 * sdl-calc-card.h - RPN (Reverse Polish) calculator simulator.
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
 * 08 Nov 25         - Modified  names  of colour properties and added  two 
 *                     more to store the default colours - MT
 *                   - Added card_reset() to restore the defaults - MT
 * 09 Nov 25         - Removed redundent linked list data structure - MT
 * 11 Nov 25         - Added label for card reference number - MT
 * 12 Nov 25         - Use a label to display program name - MT
 *                   - Allow colour of all labels to be modified - MT
 * 14 Nov 25         - Added a buffer register - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 
 */

#include "sdl-calc-register.h"

struct ocard
{
   int index;
   FILE *file;
   char *filename;
   int records;
   oregister *buffer;
   SDL_Rect position;
   SDL_Rect geometry;
   TTF_Font *font;
   struct olabel *label[12];
   unsigned int foreground;
   unsigned int alternate;
   unsigned int background;
   unsigned int label_colour;
   unsigned int function_colour;
   unsigned int colour;
   int state;
};

struct ocard *h_card_pressed(struct ocard *h_card, int i_xpos, int i_ypos);

struct ocard *h_card_create(int i_index, TTF_Font *h_font, int i_left, int i_top, int i_width, int i_height,
   unsigned int i_colour, unsigned int i_label_colour, unsigned int i_shifted_colour, int i_state);

void i_card_reset(struct ocard *h_card);

void i_card_resize(struct ocard *h_card, float f_scale);

int i_card_draw(SDL_Renderer *h_renderer, struct ocard *h_card);
