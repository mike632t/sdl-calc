/*
 * sdl-calc-font.h - RPN (Reverse Polish) calculator simulator.
 *
 * Copyright(C) 2013   MT
 *
 * Font definitions and data structures.
 *
 * This  program is free software: you can redistribute it and/or modify  it
 * under  the  terms of the GNU General Public License as published  by  the
 * Free  Software  Foundation, either version 3 of the License, or (at  your
 * option) any later version.
 *
 * This  program  is  distributed in the hope that it will  be  useful,  but
 * WITHOUT   ANY   WARRANTY;   without  even   the   implied   warranty   of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General
 * Public License for more details.
 *
 * You  should have received a copy of the GNU General Public License  along
 * with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * 09 Mar 14         - Initial version - MT
 * 10 Dec 18         - Defined DEC fonts if compiling on VMS - MT
 * 24 Feb 24         - Defined an array of alternative fonts for each style
 *                     of text required - MT
 * 24 Feb 24         - Moved font definitions to "x11-calc-fonts.c" - MT
 *                   - Defined an array of alternative fonts for each style
 *                     of  text required and select the most suitable fonts
 *                     from these alternatives to reduce the dependency  on
 *                     a single set of fonts - MT
 * 22 Apr 24         - Tidied up function prototypes - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 * 
 */
 
#include <SDL2/SDL_ttf.h>

extern TTF_Font *h_normal_font;    /* Font for function keys. */
extern TTF_Font *h_small_font;     /* Font for shifted function labels. */
extern TTF_Font *h_alternate_font; /* Font for alternate function labels. */
extern TTF_Font *h_large_font;     /* Font for numeric keys. */

extern const char *s_sans_fonts[];

TTF_Font *h_get_font(const char **s_fonts, int i_ptsize);
int i_text_width(TTF_Font *h_font, const char *s_text, int i_len);
void v_draw_text(SDL_Renderer *h_renderer, TTF_Font *h_font, unsigned int i_colour, int i_x, int i_y, const char *s_text, int i_len);

