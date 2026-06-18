/*******************************************************************************
 * Size: 12 px
 * Bpp: 4
 * Opts: --bpp 4 --size 12 --font E:\Embeddeddata\STM32_project\Smart_Watch\SquareLine Studio Project(Debugging)\IconFile\assets\iconfont_12.ttf -o E:\Embeddeddata\STM32_project\Smart_Watch\SquareLine Studio Project(Debugging)\IconFile\assets\ui_font_Icon12.c --format lvgl -r 0xe64e -r 0xe78f --no-compress --no-prefilter
 ******************************************************************************/

#include "../ui.h"

#ifndef UI_FONT_ICON12
#define UI_FONT_ICON12 1
#endif

#if UI_FONT_ICON12

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+E64E "" */
    0x0, 0x0, 0x8, 0xbb, 0xbb, 0xbb, 0xbb, 0xb9,
    0x10, 0x0, 0xb, 0x61, 0x11, 0x11, 0x11, 0x11,
    0x4a, 0x0, 0xa, 0x70, 0x0, 0x0, 0x0, 0x0,
    0x0, 0xd0, 0x8, 0x80, 0x0, 0x0, 0x0, 0x0,
    0x0, 0xd, 0x7, 0xa0, 0x0, 0x6, 0x70, 0x7,
    0x20, 0x0, 0xd4, 0xb0, 0x0, 0x0, 0xa, 0x79,
    0x90, 0x0, 0xd, 0x93, 0x0, 0x0, 0x0, 0xe,
    0xc0, 0x0, 0x0, 0xd4, 0xb0, 0x0, 0x0, 0xb,
    0x69, 0x80, 0x0, 0xd, 0x7, 0xa0, 0x0, 0x4,
    0x40, 0x8, 0x30, 0x0, 0xd0, 0x8, 0x90, 0x0,
    0x0, 0x0, 0x0, 0x0, 0xd, 0x0, 0x9, 0x70,
    0x0, 0x0, 0x0, 0x0, 0x0, 0xd0, 0x0, 0xb,
    0x61, 0x11, 0x11, 0x11, 0x11, 0x4a, 0x0, 0x0,
    0x8, 0xbb, 0xbb, 0xbb, 0xbb, 0xba, 0x10,

    /* U+E78F "" */
    0x78, 0x88, 0x88, 0x88, 0x88, 0x84, 0xef, 0xff,
    0xff, 0xff, 0xff, 0xf9, 0xdf, 0xff, 0xff, 0xff,
    0xff, 0xf7, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x57, 0x77, 0x77, 0x77,
    0x77, 0x73, 0xef, 0xff, 0xff, 0xff, 0xff, 0xf9,
    0xef, 0xff, 0xff, 0xff, 0xff, 0xf8, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 266, .box_w = 17, .box_h = 13, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 111, .adv_w = 192, .box_w = 12, .box_h = 10, .ofs_x = 0, .ofs_y = -1}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_0[] = {
    0x0, 0x141
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 58958, .range_length = 322, .glyph_id_start = 1,
        .unicode_list = unicode_list_0, .glyph_id_ofs_list = NULL, .list_length = 2, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LV_VERSION_CHECK(8, 0, 0)
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 4,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LV_VERSION_CHECK(8, 0, 0)
    .cache = &cache
#endif
};


/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LV_VERSION_CHECK(8, 0, 0)
const lv_font_t ui_font_Icon12 = {
#else
lv_font_t ui_font_Icon12 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 13,          /*The maximum line height required by the font*/
    .base_line = 2,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = 0,
    .underline_thickness = 0,
#endif
    .dsc = &font_dsc           /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
};



#endif /*#if UI_FONT_ICON12*/

