/*
 * sdl-calc-button.h - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * Button functions.
 *
 * Defines the routines and data structures used to draw a button.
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
 * 02 Jul 13         - Initial version - MT
 * 08 Aug 21         - Tidied up spelling errors in the comments - MT
 * 18 Sep 21         - Added keycode to the button properties and a  method
 *                     to determine if this corrisponds to a button - MT
 * 23 Nov 21         - Added an additional parameter to allow the alternate
 *                     function text to be defined - MT
 * 06 Dec 21         - Label text colour now explicitly defined to allow it
 *                     to be different from the main text colour- MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 
 */

struct obutton
{
   int index;
   SDL_Rect button_position;
   SDL_Rect button_geometry;
   TTF_Font *text_font;
   TTF_Font *function_font;
   TTF_Font *label_font;
   int state;
   int style;
   char key;
   char *text;
   char *function;
   char *alternate;
   char *label;
   unsigned int colour;
   unsigned int function_colour;
   unsigned int shifted_colour;
   unsigned int label_colour;
};

struct obutton *h_button_key_pressed(struct obutton *h_button, char c_key);

struct obutton *h_button_pressed(struct obutton *h_button, int i_xpos, int i_ypos);

struct obutton *h_button_create(int i_index, char c_key,
   char *s_text, char *s_function, char *s_alternate, char *s_label,
   TTF_Font *h_normal_font, TTF_Font *h_shift_font, TTF_Font *h_label_font,
   int i_left, int i_top, int i_width, int i_height,
   int i_state, int i_style,
   unsigned int i_colour, unsigned int i_function_colour,
   unsigned int i_shifted_colour, unsigned int i_label_colour);

int i_button_resize(struct obutton *h_button, float f_scale);

int i_button_draw(SDL_Renderer *h_renderer, struct obutton *h_button);
