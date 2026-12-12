/*
 * sdl-calc-font.c - RPN (Reverse Polish) calculator simulator.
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
 * https://stackoverflow.com/questions/27765649
 *
 * 24 Feb 24         - Initial version - MT
 *                   - Defined an array of alternative fonts for each style
 *                     of  text required and select the most suitable fonts
 *                     from these alternatives to reduce the dependency  on
 *                     a single set of fonts - MT
 * 25 Feb 24         - Reformatted arrays of font names in order to make it
 *                     easier to comment out unwanted fonts - MT
 * 27 Feb 24         - Set  errno to EBFONT if an error occurs loading when
 *                     loading a font - MT
 * 02 Mar 24         - Changed EBFONT to locally defined ENOFNT - MT
 * 03 Mar 24         - Updated default font names - MT
 * 07 Dec 26         - Modified to use SDL instead of X11 - MT
 *                   - Removed fallback fonts - MT
 * 11 Dec            - Define fonts for MacOS - MT
 *
 */

#define NAME           "sdl-calc-font"
#define BUILD          "0008"
#define DATE           "07 Dec 26"
#define AUTHOR         "MT"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "sdl-calc-errors.h"
#include "sdl-calc-font.h"

#include "gcc-debug.h"

TTF_Font *h_normal_font = NULL;        /* Font for function keys. */
TTF_Font *h_small_font = NULL;         /* Font for shifted function labels. */
TTF_Font *h_alternate_font = NULL;     /* Font for alternate function labels. */
TTF_Font *h_large_font = NULL;         /* Font for numeric keys. */

const char *s_sans_fonts[] =
{
#if defined(__APPLE__)
   "/Library/Fonts/DejaVuSans-Bold.ttf",                    /* MacOS */
   "/System/Library/Fonts/Supplemental/Arial Bold.ttf",     /* MacOS built-in fallback */
#else
   "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",  /* Linux */
#endif
    NULL
 };

/*
 * v_latin1_to_utf8()
 * 
 * Translate Latin-1 and X11 symbol codes to UTF-8.
 * 
 */
static void v_latin1_to_utf8(const char *s_src, int i_len, char *s_dst, size_t i_max)
{
   int i_count;                        /* Input character index. */
   size_t i_offset = 0;                /* Output buffer offset. */

   if (i_max == 0) return;

   for (i_count = 0; i_count < i_len && s_src[i_count] != '\0' && i_offset + 4 < i_max; i_count++)
   {
      unsigned char c_char = (unsigned char)s_src[i_count];

		/* Square root (U+221A) from '/¯'. */
      if (c_char == '/' && i_count + 1 < i_len && (unsigned char)s_src[i_count + 1] == 0xaf)  /* Check symbol matches '/¯'). */
      {
         s_dst[i_offset++] = (char)0xE2; 
         s_dst[i_offset++] = (char)0x88;
         s_dst[i_offset++] = (char)0x9A;
         i_count++;
      }
      /* Delta percent (U+0394 '%') from 'D%'. */
      else if ((c_char == 'D' || c_char == 'd') && i_count + 1 < i_len && s_src[i_count + 1] == '%') /* Delta percent (U+0394 '%') from 'D%'. */
      {
         s_dst[i_offset++] = (char)0xCE;
         s_dst[i_offset++] = (char)0x94;
         s_dst[i_offset++] = '%';
         i_count++;
      }
      else if (c_char == '<' && i_count + 1 < i_len && s_src[i_count + 1] == '-') /* Left arrow (U+2B05) from '<-'. */
      {
         s_dst[i_offset++] = (char)0xE2;
         s_dst[i_offset++] = (char)0xAC;
         s_dst[i_offset++] = (char)0x85;
         i_count++;
      }
      /* Degree symbol (U+00B0) from '\x07'. */
      else if (c_char == 0x07)
      {
         s_dst[i_offset++] = (char)0xC2;
         s_dst[i_offset++] = (char)0xB0;
      }
		/* Less than or equal (U+2264) from '\x1a'. */
      else if (c_char == 0x1a)         
      {
         s_dst[i_offset++] = (char)0xE2;
         s_dst[i_offset++] = (char)0x89;
         s_dst[i_offset++] = (char)0xA4;
      }
      /* Lowercase pi (U+03C0) from '\x1c'. */
      else if (c_char == 0x1c)
      {
         s_dst[i_offset++] = (char)0xCF;
         s_dst[i_offset++] = (char)0x80;
      }
      /* Not equal (U+2260) from '\x1d'. */
      else if (c_char == 0x1d)
      {
         s_dst[i_offset++] = (char)0xE2;
         s_dst[i_offset++] = (char)0x89;
         s_dst[i_offset++] = (char)0xA0;
      }
      /* Greater than or equal (U+2265) from '\x1e'. */
      else if (c_char == 0x1e)
      {
         s_dst[i_offset++] = (char)0xE2;
         s_dst[i_offset++] = (char)0x89;
         s_dst[i_offset++] = (char)0xA5;
      }
      else if (c_char < 0x80)          /* Standard 7-bit ASCII. */
      {
         s_dst[i_offset++] = (char)c_char;
      }
      else                             /* ISO-8859-1 extended characters. */
      {
         s_dst[i_offset++] = (char)(0xC0 | (c_char >> 6));
         s_dst[i_offset++] = (char)(0x80 | (c_char & 0x3F));
      }
   }
   s_dst[i_offset] = '\0';
}

/*
 * h_get_font - Load the first available TrueType/OpenType font from a list.
 */
 
TTF_Font *h_get_font(const char **s_fonts, int i_ptsize)
{
   TTF_Font *h_font = NULL; /* Pointer to loaded font. */
   int i_count;             /* Font list index. */

   for (i_count = 0; s_fonts[i_count] != NULL; i_count++)
   {
      h_font = TTF_OpenFont(s_fonts[i_count], i_ptsize);
      if (h_font != NULL)
      {
         debug(printf("Successfully loaded font '%s' (%dpt)\n", s_fonts[i_count], i_ptsize));
         break;
      }
      debug(printf("Unable to load font '%s'\n", s_fonts[i_count]));
      errno = ENOFNT;
   }
   return h_font;
}

/*
 * i_text_width - Calculate the rendered pixel width of a string.
 */
int i_text_width(TTF_Font *h_font, const char *s_text, int i_len)
{
   char s_buf[256];        	/* UTF-8 conversion buffer. */
   int i_width = 0;         /* Rendered text width in pixels. */
   int i_height = 0;        /* Rendered text height in pixels. */

   if (!h_font || !s_text || i_len <= 0) return 0;
   v_latin1_to_utf8(s_text, i_len, s_buf, sizeof(s_buf));

   TTF_SizeUTF8(h_font, s_buf, &i_width, &i_height);
   return i_width;
}

/*
 * v_draw_text - Render a string at the specified baseline coordinates.
 */
void v_draw_text(SDL_Renderer *h_renderer, TTF_Font *h_font, unsigned int i_colour, int i_x, int i_y, const char *s_text, int i_len)
{
   char s_buf[256];         /* UTF-8 conversion buffer. */
   SDL_Color o_fg;          /* Foreground text colour. */
   SDL_Surface *h_surface;  /* Temporary rendered text surface. */
   SDL_Texture *h_texture;  /* Hardware texture for blitting. */
   SDL_Rect o_dst;          /* Destination bounding rectangle. */

   if (!h_renderer || !h_font || !s_text || i_len <= 0) return;
   v_latin1_to_utf8(s_text, i_len, s_buf, sizeof(s_buf));
   if (s_buf[0] == '\0') return;

   o_fg.r = (i_colour >> 16) & 0xff;
   o_fg.g = (i_colour >> 8) & 0xff;
   o_fg.b = i_colour & 0xff;
   o_fg.a = 255;

   h_surface = TTF_RenderUTF8_Blended(h_font, s_buf, o_fg);
   if (!h_surface) return;

   h_texture = SDL_CreateTextureFromSurface(h_renderer, h_surface);
   if (h_texture)
   {
      o_dst.x = i_x;
      o_dst.y = i_y - TTF_FontAscent(h_font);
      o_dst.w = h_surface->w;
      o_dst.h = h_surface->h;
      SDL_RenderCopy(h_renderer, h_texture, NULL, &o_dst);
      SDL_DestroyTexture(h_texture);
   }
   SDL_FreeSurface(h_surface);
}
