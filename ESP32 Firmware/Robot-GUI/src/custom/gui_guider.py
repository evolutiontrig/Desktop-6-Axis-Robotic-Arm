# Copyright 2022 NXP
# SPDX-License-Identifier: MIT
# The auto-generated can only be used on NXP devices

import SDL
import utime as time
import usys as sys
import lvgl as lv
import lodepng as png
import ustruct

lv.init()
SDL.init(w=320,h=240)

# Register SDL display driver.
disp_buf1 = lv.disp_draw_buf_t()
buf1_1 = bytearray(320*10)
disp_buf1.init(buf1_1, None, len(buf1_1)//4)
disp_drv = lv.disp_drv_t()
disp_drv.init()
disp_drv.draw_buf = disp_buf1
disp_drv.flush_cb = SDL.monitor_flush
disp_drv.hor_res = 320
disp_drv.ver_res = 240
disp_drv.register()

# Regsiter SDL mouse driver
indev_drv = lv.indev_drv_t()
indev_drv.init() 
indev_drv.type = lv.INDEV_TYPE.POINTER
indev_drv.read_cb = SDL.mouse_read
indev_drv.register()

# Below: Taken from https://github.com/lvgl/lv_binding_micropython/blob/master/driver/js/imagetools.py#L22-L94

COLOR_SIZE = lv.color_t.__SIZE__
COLOR_IS_SWAPPED = hasattr(lv.color_t().ch,'green_h')

class lodepng_error(RuntimeError):
    def __init__(self, err):
        if type(err) is int:
            super().__init__(png.error_text(err))
        else:
            super().__init__(err)

# Parse PNG file header
# Taken from https://github.com/shibukawa/imagesize_py/blob/ffef30c1a4715c5acf90e8945ceb77f4a2ed2d45/imagesize.py#L63-L85

def get_png_info(decoder, src, header):
    # Only handle variable image types

    if lv.img.src_get_type(src) != lv.img.SRC.VARIABLE:
        return lv.RES.INV

    data = lv.img_dsc_t.__cast__(src).data
    if data == None:
        return lv.RES.INV

    png_header = bytes(data.__dereference__(24))

    if png_header.startswith(b'\211PNG\r\n\032\n'):
        if png_header[12:16] == b'IHDR':
            start = 16
        # Maybe this is for an older PNG version.
        else:
            start = 8
        try:
            width, height = ustruct.unpack(">LL", png_header[start:start+8])
        except ustruct.error:
            return lv.RES.INV
    else:
        return lv.RES.INV

    header.always_zero = 0
    header.w = width
    header.h = height
    header.cf = lv.img.CF.TRUE_COLOR_ALPHA

    return lv.RES.OK

def convert_rgba8888_to_bgra8888(img_view):
    for i in range(0, len(img_view), lv.color_t.__SIZE__):
        ch = lv.color_t.__cast__(img_view[i:i]).ch
        ch.red, ch.blue = ch.blue, ch.red

# Read and parse PNG file

def open_png(decoder, dsc):
    img_dsc = lv.img_dsc_t.__cast__(dsc.src)
    png_data = img_dsc.data
    png_size = img_dsc.data_size
    png_decoded = png.C_Pointer()
    png_width = png.C_Pointer()
    png_height = png.C_Pointer()
    error = png.decode32(png_decoded, png_width, png_height, png_data, png_size)
    if error:
        raise lodepng_error(error)
    img_size = png_width.int_val * png_height.int_val * 4
    img_data = png_decoded.ptr_val
    img_view = img_data.__dereference__(img_size)

    if COLOR_SIZE == 4:
        convert_rgba8888_to_bgra8888(img_view)
    else:
        raise lodepng_error("Error: Color mode not supported yet!")

    dsc.img_data = img_data
    return lv.RES.OK

# Above: Taken from https://github.com/lvgl/lv_binding_micropython/blob/master/driver/js/imagetools.py#L22-L94

decoder = lv.img.decoder_create()
decoder.info_cb = get_png_info
decoder.open_cb = open_png

def anim_x_cb(obj, v):
    obj.set_x(v)

def anim_y_cb(obj, v):
    obj.set_y(v)

def ta_event_cb(e,kb):
    code = e.get_code()
    ta = e.get_target()
    if code == lv.EVENT.FOCUSED:
        kb.set_textarea(ta)
        kb.move_foreground()
        kb.clear_flag(lv.obj.FLAG.HIDDEN)

    if code == lv.EVENT.DEFOCUSED:
        kb.set_textarea(None)
        kb.move_background()
        kb.add_flag(lv.obj.FLAG.HIDDEN)


load = lv.obj()
load.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
# create style style_load_main_main_default
style_load_main_main_default = lv.style_t()
style_load_main_main_default.init()
style_load_main_main_default.set_bg_color(lv.color_make(0x00,0x00,0x00))
style_load_main_main_default.set_bg_opa(255)

# add style for load
load.add_style(style_load_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

load_spinner_1 = lv.spinner(load, 1000, 80)
load_spinner_1.set_pos(int(130),int(144))
load_spinner_1.set_size(60,60)
load_spinner_1.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
# create style style_load_spinner_1_main_main_default
style_load_spinner_1_main_main_default = lv.style_t()
style_load_spinner_1_main_main_default.init()
style_load_spinner_1_main_main_default.set_bg_color(lv.color_make(0xee,0xee,0xf6))
style_load_spinner_1_main_main_default.set_bg_grad_color(lv.color_make(0xee,0xee,0xf6))
style_load_spinner_1_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_load_spinner_1_main_main_default.set_bg_opa(0)
style_load_spinner_1_main_main_default.set_pad_left(5)
style_load_spinner_1_main_main_default.set_pad_right(5)
style_load_spinner_1_main_main_default.set_pad_top(5)
style_load_spinner_1_main_main_default.set_pad_bottom(5)
style_load_spinner_1_main_main_default.set_arc_color(lv.color_make(0x00,0x00,0x00))
style_load_spinner_1_main_main_default.set_arc_width(3)

# add style for load_spinner_1
load_spinner_1.add_style(style_load_spinner_1_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

# create style style_load_spinner_1_main_indicator_default
style_load_spinner_1_main_indicator_default = lv.style_t()
style_load_spinner_1_main_indicator_default.init()
style_load_spinner_1_main_indicator_default.set_arc_color(lv.color_make(0x21,0x95,0xf6))
style_load_spinner_1_main_indicator_default.set_arc_width(12)

# add style for load_spinner_1
load_spinner_1.add_style(style_load_spinner_1_main_indicator_default, lv.PART.INDICATOR|lv.STATE.DEFAULT)

load_label_1 = lv.label(load)
load_label_1.set_pos(int(23),int(30))
load_label_1.set_size(267,37)
load_label_1.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
load_label_1.set_text("机械臂运动控制系统V1.0")
load_label_1.set_long_mode(lv.label.LONG.WRAP)
# create style style_load_label_1_main_main_default
style_load_label_1_main_main_default = lv.style_t()
style_load_label_1_main_main_default.init()
style_load_label_1_main_main_default.set_radius(0)
style_load_label_1_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_load_label_1_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_load_label_1_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_load_label_1_main_main_default.set_bg_opa(0)
style_load_label_1_main_main_default.set_text_color(lv.color_make(0xe7,0xe0,0x08))
try:
    style_load_label_1_main_main_default.set_text_font(lv.font_simsun_21)
except AttributeError:
    try:
        style_load_label_1_main_main_default.set_text_font(lv.font_montserrat_21)
    except AttributeError:
        style_load_label_1_main_main_default.set_text_font(lv.font_montserrat_16)
style_load_label_1_main_main_default.set_text_letter_space(2)
style_load_label_1_main_main_default.set_text_line_space(0)
style_load_label_1_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_load_label_1_main_main_default.set_pad_left(0)
style_load_label_1_main_main_default.set_pad_right(0)
style_load_label_1_main_main_default.set_pad_top(8)
style_load_label_1_main_main_default.set_pad_bottom(0)

# add style for load_label_1
load_label_1.add_style(style_load_label_1_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

load_label_2 = lv.label(load)
load_label_2.set_pos(int(86),int(73))
load_label_2.set_size(148,33)
load_label_2.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
load_label_2.set_text("正在初始化……")
load_label_2.set_long_mode(lv.label.LONG.WRAP)
# create style style_load_label_2_main_main_default
style_load_label_2_main_main_default = lv.style_t()
style_load_label_2_main_main_default.init()
style_load_label_2_main_main_default.set_radius(0)
style_load_label_2_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_load_label_2_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_load_label_2_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_load_label_2_main_main_default.set_bg_opa(0)
style_load_label_2_main_main_default.set_text_color(lv.color_make(0x48,0xe6,0x0f))
try:
    style_load_label_2_main_main_default.set_text_font(lv.font_simsun_13)
except AttributeError:
    try:
        style_load_label_2_main_main_default.set_text_font(lv.font_montserrat_13)
    except AttributeError:
        style_load_label_2_main_main_default.set_text_font(lv.font_montserrat_16)
style_load_label_2_main_main_default.set_text_letter_space(2)
style_load_label_2_main_main_default.set_text_line_space(0)
style_load_label_2_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_load_label_2_main_main_default.set_pad_left(0)
style_load_label_2_main_main_default.set_pad_right(0)
style_load_label_2_main_main_default.set_pad_top(8)
style_load_label_2_main_main_default.set_pad_bottom(0)

# add style for load_label_2
load_label_2.add_style(style_load_label_2_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

load_label_3 = lv.label(load)
load_label_3.set_pos(int(228),int(210))
load_label_3.set_size(92,28)
load_label_3.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
load_label_3.set_text("By：王懿杨")
load_label_3.set_long_mode(lv.label.LONG.WRAP)
# create style style_load_label_3_main_main_default
style_load_label_3_main_main_default = lv.style_t()
style_load_label_3_main_main_default.init()
style_load_label_3_main_main_default.set_radius(0)
style_load_label_3_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_load_label_3_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_load_label_3_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_load_label_3_main_main_default.set_bg_opa(0)
style_load_label_3_main_main_default.set_text_color(lv.color_make(0x5b,0xb3,0xfb))
try:
    style_load_label_3_main_main_default.set_text_font(lv.font_simsun_15)
except AttributeError:
    try:
        style_load_label_3_main_main_default.set_text_font(lv.font_montserrat_15)
    except AttributeError:
        style_load_label_3_main_main_default.set_text_font(lv.font_montserrat_16)
style_load_label_3_main_main_default.set_text_letter_space(2)
style_load_label_3_main_main_default.set_text_line_space(0)
style_load_label_3_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_load_label_3_main_main_default.set_pad_left(0)
style_load_label_3_main_main_default.set_pad_right(0)
style_load_label_3_main_main_default.set_pad_top(8)
style_load_label_3_main_main_default.set_pad_bottom(0)

# add style for load_label_3
load_label_3.add_style(style_load_label_3_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main = lv.obj()
main.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
# create style style_main_main_main_default
style_main_main_main_default = lv.style_t()
style_main_main_main_default.init()
style_main_main_main_default.set_bg_color(lv.color_make(0x00,0x00,0x00))
style_main_main_main_default.set_bg_opa(255)

# add style for main
main.add_style(style_main_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_1 = lv.label(main)
main_label_1.set_pos(int(10),int(10))
main_label_1.set_size(90,32)
main_label_1.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_1.set_text("关节1 90.1")
main_label_1.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_1_main_main_default
style_main_label_1_main_main_default = lv.style_t()
style_main_label_1_main_main_default.init()
style_main_label_1_main_main_default.set_radius(0)
style_main_label_1_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_label_1_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_1_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_label_1_main_main_default.set_bg_opa(192)
style_main_label_1_main_main_default.set_shadow_width(3)
style_main_label_1_main_main_default.set_shadow_color(lv.color_make(0x23,0xd6,0xf6))
style_main_label_1_main_main_default.set_shadow_opa(255)
style_main_label_1_main_main_default.set_shadow_spread(3)
style_main_label_1_main_main_default.set_shadow_ofs_x(0)
style_main_label_1_main_main_default.set_shadow_ofs_y(0)
style_main_label_1_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_label_1_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_label_1_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_label_1_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_1_main_main_default.set_text_letter_space(2)
style_main_label_1_main_main_default.set_text_line_space(0)
style_main_label_1_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_1_main_main_default.set_pad_left(0)
style_main_label_1_main_main_default.set_pad_right(0)
style_main_label_1_main_main_default.set_pad_top(8)
style_main_label_1_main_main_default.set_pad_bottom(0)

# add style for main_label_1
main_label_1.add_style(style_main_label_1_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_2 = lv.label(main)
main_label_2.set_pos(int(10),int(58))
main_label_2.set_size(90,32)
main_label_2.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_2.set_text("关节2 90.1")
main_label_2.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_2_main_main_default
style_main_label_2_main_main_default = lv.style_t()
style_main_label_2_main_main_default.init()
style_main_label_2_main_main_default.set_radius(0)
style_main_label_2_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_label_2_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_2_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_label_2_main_main_default.set_bg_opa(192)
style_main_label_2_main_main_default.set_shadow_width(3)
style_main_label_2_main_main_default.set_shadow_color(lv.color_make(0x23,0xd6,0xf6))
style_main_label_2_main_main_default.set_shadow_opa(255)
style_main_label_2_main_main_default.set_shadow_spread(3)
style_main_label_2_main_main_default.set_shadow_ofs_x(0)
style_main_label_2_main_main_default.set_shadow_ofs_y(0)
style_main_label_2_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_label_2_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_label_2_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_label_2_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_2_main_main_default.set_text_letter_space(2)
style_main_label_2_main_main_default.set_text_line_space(0)
style_main_label_2_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_2_main_main_default.set_pad_left(0)
style_main_label_2_main_main_default.set_pad_right(0)
style_main_label_2_main_main_default.set_pad_top(8)
style_main_label_2_main_main_default.set_pad_bottom(0)

# add style for main_label_2
main_label_2.add_style(style_main_label_2_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_3 = lv.label(main)
main_label_3.set_pos(int(115),int(10))
main_label_3.set_size(90,32)
main_label_3.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_3.set_text("关节3 90.1")
main_label_3.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_3_main_main_default
style_main_label_3_main_main_default = lv.style_t()
style_main_label_3_main_main_default.init()
style_main_label_3_main_main_default.set_radius(0)
style_main_label_3_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_label_3_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_3_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_label_3_main_main_default.set_bg_opa(192)
style_main_label_3_main_main_default.set_shadow_width(3)
style_main_label_3_main_main_default.set_shadow_color(lv.color_make(0x23,0xf6,0x2a))
style_main_label_3_main_main_default.set_shadow_opa(255)
style_main_label_3_main_main_default.set_shadow_spread(3)
style_main_label_3_main_main_default.set_shadow_ofs_x(0)
style_main_label_3_main_main_default.set_shadow_ofs_y(0)
style_main_label_3_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_label_3_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_label_3_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_label_3_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_3_main_main_default.set_text_letter_space(2)
style_main_label_3_main_main_default.set_text_line_space(0)
style_main_label_3_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_3_main_main_default.set_pad_left(0)
style_main_label_3_main_main_default.set_pad_right(0)
style_main_label_3_main_main_default.set_pad_top(8)
style_main_label_3_main_main_default.set_pad_bottom(0)

# add style for main_label_3
main_label_3.add_style(style_main_label_3_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_4 = lv.label(main)
main_label_4.set_pos(int(115),int(58))
main_label_4.set_size(90,32)
main_label_4.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_4.set_text("关节4 90.1")
main_label_4.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_4_main_main_default
style_main_label_4_main_main_default = lv.style_t()
style_main_label_4_main_main_default.init()
style_main_label_4_main_main_default.set_radius(0)
style_main_label_4_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_label_4_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_4_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_label_4_main_main_default.set_bg_opa(192)
style_main_label_4_main_main_default.set_shadow_width(3)
style_main_label_4_main_main_default.set_shadow_color(lv.color_make(0x23,0xf6,0x2a))
style_main_label_4_main_main_default.set_shadow_opa(255)
style_main_label_4_main_main_default.set_shadow_spread(3)
style_main_label_4_main_main_default.set_shadow_ofs_x(0)
style_main_label_4_main_main_default.set_shadow_ofs_y(0)
style_main_label_4_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_label_4_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_label_4_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_label_4_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_4_main_main_default.set_text_letter_space(2)
style_main_label_4_main_main_default.set_text_line_space(0)
style_main_label_4_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_4_main_main_default.set_pad_left(0)
style_main_label_4_main_main_default.set_pad_right(0)
style_main_label_4_main_main_default.set_pad_top(8)
style_main_label_4_main_main_default.set_pad_bottom(0)

# add style for main_label_4
main_label_4.add_style(style_main_label_4_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_5 = lv.label(main)
main_label_5.set_pos(int(220),int(10))
main_label_5.set_size(90,32)
main_label_5.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_5.set_text("关节5 90.1")
main_label_5.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_5_main_main_default
style_main_label_5_main_main_default = lv.style_t()
style_main_label_5_main_main_default.init()
style_main_label_5_main_main_default.set_radius(0)
style_main_label_5_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_label_5_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_5_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_label_5_main_main_default.set_bg_opa(192)
style_main_label_5_main_main_default.set_shadow_width(3)
style_main_label_5_main_main_default.set_shadow_color(lv.color_make(0xdd,0xf6,0x23))
style_main_label_5_main_main_default.set_shadow_opa(255)
style_main_label_5_main_main_default.set_shadow_spread(3)
style_main_label_5_main_main_default.set_shadow_ofs_x(0)
style_main_label_5_main_main_default.set_shadow_ofs_y(0)
style_main_label_5_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_label_5_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_label_5_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_label_5_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_5_main_main_default.set_text_letter_space(2)
style_main_label_5_main_main_default.set_text_line_space(0)
style_main_label_5_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_5_main_main_default.set_pad_left(0)
style_main_label_5_main_main_default.set_pad_right(0)
style_main_label_5_main_main_default.set_pad_top(8)
style_main_label_5_main_main_default.set_pad_bottom(0)

# add style for main_label_5
main_label_5.add_style(style_main_label_5_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_6 = lv.label(main)
main_label_6.set_pos(int(220),int(58))
main_label_6.set_size(90,32)
main_label_6.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_6.set_text("关节6 90.1")
main_label_6.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_6_main_main_default
style_main_label_6_main_main_default = lv.style_t()
style_main_label_6_main_main_default.init()
style_main_label_6_main_main_default.set_radius(0)
style_main_label_6_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_label_6_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_6_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_label_6_main_main_default.set_bg_opa(192)
style_main_label_6_main_main_default.set_shadow_width(3)
style_main_label_6_main_main_default.set_shadow_color(lv.color_make(0xdd,0xf6,0x23))
style_main_label_6_main_main_default.set_shadow_opa(255)
style_main_label_6_main_main_default.set_shadow_spread(3)
style_main_label_6_main_main_default.set_shadow_ofs_x(0)
style_main_label_6_main_main_default.set_shadow_ofs_y(0)
style_main_label_6_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_label_6_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_label_6_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_label_6_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_6_main_main_default.set_text_letter_space(2)
style_main_label_6_main_main_default.set_text_line_space(0)
style_main_label_6_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_6_main_main_default.set_pad_left(0)
style_main_label_6_main_main_default.set_pad_right(0)
style_main_label_6_main_main_default.set_pad_top(8)
style_main_label_6_main_main_default.set_pad_bottom(0)

# add style for main_label_6
main_label_6.add_style(style_main_label_6_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_7 = lv.label(main)
main_label_7.set_pos(int(215),int(200))
main_label_7.set_size(100,32)
main_label_7.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_7.set_text("机械臂运动控制系统V1.0 -wyy")
main_label_7.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_7_main_main_default
style_main_label_7_main_main_default = lv.style_t()
style_main_label_7_main_main_default.init()
style_main_label_7_main_main_default.set_radius(0)
style_main_label_7_main_main_default.set_bg_color(lv.color_make(0x11,0x00,0xff))
style_main_label_7_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_7_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_7_main_main_default.set_bg_opa(0)
style_main_label_7_main_main_default.set_text_color(lv.color_make(0x00,0xe1,0xff))
try:
    style_main_label_7_main_main_default.set_text_font(lv.font_simsun_12)
except AttributeError:
    try:
        style_main_label_7_main_main_default.set_text_font(lv.font_montserrat_12)
    except AttributeError:
        style_main_label_7_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_7_main_main_default.set_text_letter_space(2)
style_main_label_7_main_main_default.set_text_line_space(0)
style_main_label_7_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_7_main_main_default.set_pad_left(0)
style_main_label_7_main_main_default.set_pad_right(0)
style_main_label_7_main_main_default.set_pad_top(8)
style_main_label_7_main_main_default.set_pad_bottom(0)

# add style for main_label_7
main_label_7.add_style(style_main_label_7_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_8 = lv.label(main)
main_label_8.set_pos(int(10),int(99))
main_label_8.set_size(50,24)
main_label_8.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_8.set_text("温度1:")
main_label_8.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_8_main_main_default
style_main_label_8_main_main_default = lv.style_t()
style_main_label_8_main_main_default.init()
style_main_label_8_main_main_default.set_radius(0)
style_main_label_8_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_8_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_8_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_8_main_main_default.set_bg_opa(0)
style_main_label_8_main_main_default.set_text_color(lv.color_make(0x00,0xe1,0xff))
try:
    style_main_label_8_main_main_default.set_text_font(lv.font_simsun_13)
except AttributeError:
    try:
        style_main_label_8_main_main_default.set_text_font(lv.font_montserrat_13)
    except AttributeError:
        style_main_label_8_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_8_main_main_default.set_text_letter_space(2)
style_main_label_8_main_main_default.set_text_line_space(0)
style_main_label_8_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_8_main_main_default.set_pad_left(0)
style_main_label_8_main_main_default.set_pad_right(0)
style_main_label_8_main_main_default.set_pad_top(8)
style_main_label_8_main_main_default.set_pad_bottom(0)

# add style for main_label_8
main_label_8.add_style(style_main_label_8_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_9 = lv.label(main)
main_label_9.set_pos(int(155),int(99))
main_label_9.set_size(50,24)
main_label_9.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_9.set_text("温度2:")
main_label_9.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_9_main_main_default
style_main_label_9_main_main_default = lv.style_t()
style_main_label_9_main_main_default.init()
style_main_label_9_main_main_default.set_radius(0)
style_main_label_9_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_9_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_9_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_9_main_main_default.set_bg_opa(0)
style_main_label_9_main_main_default.set_text_color(lv.color_make(0x00,0xe1,0xff))
try:
    style_main_label_9_main_main_default.set_text_font(lv.font_simsun_13)
except AttributeError:
    try:
        style_main_label_9_main_main_default.set_text_font(lv.font_montserrat_13)
    except AttributeError:
        style_main_label_9_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_9_main_main_default.set_text_letter_space(2)
style_main_label_9_main_main_default.set_text_line_space(0)
style_main_label_9_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_9_main_main_default.set_pad_left(0)
style_main_label_9_main_main_default.set_pad_right(0)
style_main_label_9_main_main_default.set_pad_top(8)
style_main_label_9_main_main_default.set_pad_bottom(0)

# add style for main_label_9
main_label_9.add_style(style_main_label_9_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_10 = lv.label(main)
main_label_10.set_pos(int(45),int(97))
main_label_10.set_size(100,32)
main_label_10.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_10.set_text("53.6")
main_label_10.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_10_main_main_default
style_main_label_10_main_main_default = lv.style_t()
style_main_label_10_main_main_default.init()
style_main_label_10_main_main_default.set_radius(0)
style_main_label_10_main_main_default.set_bg_color(lv.color_make(0xf6,0x23,0x23))
style_main_label_10_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_10_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_10_main_main_default.set_bg_opa(0)
style_main_label_10_main_main_default.set_text_color(lv.color_make(0xff,0x00,0x26))
try:
    style_main_label_10_main_main_default.set_text_font(lv.font_simsun_16)
except AttributeError:
    try:
        style_main_label_10_main_main_default.set_text_font(lv.font_montserrat_16)
    except AttributeError:
        style_main_label_10_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_10_main_main_default.set_text_letter_space(2)
style_main_label_10_main_main_default.set_text_line_space(0)
style_main_label_10_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_10_main_main_default.set_pad_left(0)
style_main_label_10_main_main_default.set_pad_right(0)
style_main_label_10_main_main_default.set_pad_top(8)
style_main_label_10_main_main_default.set_pad_bottom(0)

# add style for main_label_10
main_label_10.add_style(style_main_label_10_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_11 = lv.label(main)
main_label_11.set_pos(int(189),int(97))
main_label_11.set_size(100,32)
main_label_11.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_11.set_text("23.7")
main_label_11.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_11_main_main_default
style_main_label_11_main_main_default = lv.style_t()
style_main_label_11_main_main_default.init()
style_main_label_11_main_main_default.set_radius(0)
style_main_label_11_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_11_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_11_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_11_main_main_default.set_bg_opa(0)
style_main_label_11_main_main_default.set_text_color(lv.color_make(0x00,0xff,0x2a))
try:
    style_main_label_11_main_main_default.set_text_font(lv.font_simsun_16)
except AttributeError:
    try:
        style_main_label_11_main_main_default.set_text_font(lv.font_montserrat_16)
    except AttributeError:
        style_main_label_11_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_11_main_main_default.set_text_letter_space(2)
style_main_label_11_main_main_default.set_text_line_space(0)
style_main_label_11_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_11_main_main_default.set_pad_left(0)
style_main_label_11_main_main_default.set_pad_right(0)
style_main_label_11_main_main_default.set_pad_top(8)
style_main_label_11_main_main_default.set_pad_bottom(0)

# add style for main_label_11
main_label_11.add_style(style_main_label_11_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_1 = lv.btn(main)
main_btn_1.set_pos(int(77),int(135))
main_btn_1.set_size(48,24)
main_btn_1.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_1_label = lv.label(main_btn_1)
main_btn_1_label.set_text("6")
main_btn_1.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_1_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_1_main_main_default
style_main_btn_1_main_main_default = lv.style_t()
style_main_btn_1_main_main_default.init()
style_main_btn_1_main_main_default.set_radius(5)
style_main_btn_1_main_main_default.set_bg_color(lv.color_make(0xcd,0x26,0xd9))
style_main_btn_1_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_1_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.HOR)
style_main_btn_1_main_main_default.set_bg_opa(255)
style_main_btn_1_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_1_main_main_default.set_border_width(0)
style_main_btn_1_main_main_default.set_border_opa(255)
style_main_btn_1_main_main_default.set_text_color(lv.color_make(0x00,0xff,0x2a))
try:
    style_main_btn_1_main_main_default.set_text_font(lv.font_Acme_Regular_20)
except AttributeError:
    try:
        style_main_btn_1_main_main_default.set_text_font(lv.font_montserrat_20)
    except AttributeError:
        style_main_btn_1_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_1_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_1
main_btn_1.add_style(style_main_btn_1_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_2 = lv.btn(main)
main_btn_2.set_pos(int(221),int(135))
main_btn_2.set_size(36,24)
main_btn_2.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_2_label = lv.label(main_btn_2)
main_btn_2_label.set_text("15")
main_btn_2.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_2_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_2_main_main_default
style_main_btn_2_main_main_default = lv.style_t()
style_main_btn_2_main_main_default.init()
style_main_btn_2_main_main_default.set_radius(5)
style_main_btn_2_main_main_default.set_bg_color(lv.color_make(0xcd,0x26,0xd9))
style_main_btn_2_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_2_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.HOR)
style_main_btn_2_main_main_default.set_bg_opa(255)
style_main_btn_2_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_2_main_main_default.set_border_width(0)
style_main_btn_2_main_main_default.set_border_opa(255)
style_main_btn_2_main_main_default.set_text_color(lv.color_make(0x00,0xff,0x2a))
try:
    style_main_btn_2_main_main_default.set_text_font(lv.font_simsun_20)
except AttributeError:
    try:
        style_main_btn_2_main_main_default.set_text_font(lv.font_montserrat_20)
    except AttributeError:
        style_main_btn_2_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_2_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_2
main_btn_2.add_style(style_main_btn_2_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_12 = lv.label(main)
main_label_12.set_pos(int(5),int(132))
main_label_12.set_size(72,36)
main_label_12.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_12.set_text("选择关节:")
main_label_12.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_12_main_main_default
style_main_label_12_main_main_default = lv.style_t()
style_main_label_12_main_main_default.init()
style_main_label_12_main_main_default.set_radius(0)
style_main_label_12_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_12_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_12_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_12_main_main_default.set_bg_opa(0)
style_main_label_12_main_main_default.set_text_color(lv.color_make(0x00,0xe1,0xff))
try:
    style_main_label_12_main_main_default.set_text_font(lv.font_simsun_13)
except AttributeError:
    try:
        style_main_label_12_main_main_default.set_text_font(lv.font_montserrat_13)
    except AttributeError:
        style_main_label_12_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_12_main_main_default.set_text_letter_space(2)
style_main_label_12_main_main_default.set_text_line_space(0)
style_main_label_12_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_12_main_main_default.set_pad_left(0)
style_main_label_12_main_main_default.set_pad_right(0)
style_main_label_12_main_main_default.set_pad_top(8)
style_main_label_12_main_main_default.set_pad_bottom(0)

# add style for main_label_12
main_label_12.add_style(style_main_label_12_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_label_13 = lv.label(main)
main_label_13.set_pos(int(134),int(132))
main_label_13.set_size(85,35)
main_label_13.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_label_13.set_text("选择角位置:")
main_label_13.set_long_mode(lv.label.LONG.WRAP)
# create style style_main_label_13_main_main_default
style_main_label_13_main_main_default = lv.style_t()
style_main_label_13_main_main_default.init()
style_main_label_13_main_main_default.set_radius(0)
style_main_label_13_main_main_default.set_bg_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_13_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_label_13_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.NONE)
style_main_label_13_main_main_default.set_bg_opa(0)
style_main_label_13_main_main_default.set_text_color(lv.color_make(0x00,0xe1,0xff))
try:
    style_main_label_13_main_main_default.set_text_font(lv.font_simsun_13)
except AttributeError:
    try:
        style_main_label_13_main_main_default.set_text_font(lv.font_montserrat_13)
    except AttributeError:
        style_main_label_13_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_label_13_main_main_default.set_text_letter_space(2)
style_main_label_13_main_main_default.set_text_line_space(0)
style_main_label_13_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)
style_main_label_13_main_main_default.set_pad_left(0)
style_main_label_13_main_main_default.set_pad_right(0)
style_main_label_13_main_main_default.set_pad_top(8)
style_main_label_13_main_main_default.set_pad_bottom(0)

# add style for main_label_13
main_label_13.add_style(style_main_label_13_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_3 = lv.btn(main)
main_btn_3.set_pos(int(266),int(135))
main_btn_3.set_size(48,24)
main_btn_3.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_3_label = lv.label(main_btn_3)
main_btn_3_label.set_text("-15")
main_btn_3.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_3_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_3_main_main_default
style_main_btn_3_main_main_default = lv.style_t()
style_main_btn_3_main_main_default.init()
style_main_btn_3_main_main_default.set_radius(5)
style_main_btn_3_main_main_default.set_bg_color(lv.color_make(0xcd,0x26,0xd9))
style_main_btn_3_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_3_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.HOR)
style_main_btn_3_main_main_default.set_bg_opa(255)
style_main_btn_3_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_3_main_main_default.set_border_width(0)
style_main_btn_3_main_main_default.set_border_opa(255)
style_main_btn_3_main_main_default.set_text_color(lv.color_make(0x00,0xff,0x2a))
try:
    style_main_btn_3_main_main_default.set_text_font(lv.font_simsun_20)
except AttributeError:
    try:
        style_main_btn_3_main_main_default.set_text_font(lv.font_montserrat_20)
    except AttributeError:
        style_main_btn_3_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_3_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_3
main_btn_3.add_style(style_main_btn_3_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_4 = lv.btn(main)
main_btn_4.set_pos(int(20),int(181))
main_btn_4.set_size(80,40)
main_btn_4.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_4_label = lv.label(main_btn_4)
main_btn_4_label.set_text("角度+5")
main_btn_4.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_4_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_4_main_main_default
style_main_btn_4_main_main_default = lv.style_t()
style_main_btn_4_main_main_default.init()
style_main_btn_4_main_main_default.set_radius(5)
style_main_btn_4_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_btn_4_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_4_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_btn_4_main_main_default.set_bg_opa(255)
style_main_btn_4_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_4_main_main_default.set_border_width(0)
style_main_btn_4_main_main_default.set_border_opa(255)
style_main_btn_4_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_btn_4_main_main_default.set_text_font(lv.font_simsun_16)
except AttributeError:
    try:
        style_main_btn_4_main_main_default.set_text_font(lv.font_montserrat_16)
    except AttributeError:
        style_main_btn_4_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_4_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_4
main_btn_4.add_style(style_main_btn_4_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_5 = lv.btn(main)
main_btn_5.set_pos(int(120),int(181))
main_btn_5.set_size(80,40)
main_btn_5.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_5_label = lv.label(main_btn_5)
main_btn_5_label.set_text("角度-5")
main_btn_5.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_5_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_5_main_main_default
style_main_btn_5_main_main_default = lv.style_t()
style_main_btn_5_main_main_default.init()
style_main_btn_5_main_main_default.set_radius(5)
style_main_btn_5_main_main_default.set_bg_color(lv.color_make(0x0f,0x0b,0xea))
style_main_btn_5_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_5_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.VER)
style_main_btn_5_main_main_default.set_bg_opa(255)
style_main_btn_5_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_5_main_main_default.set_border_width(0)
style_main_btn_5_main_main_default.set_border_opa(255)
style_main_btn_5_main_main_default.set_text_color(lv.color_make(0xf1,0x8e,0x1e))
try:
    style_main_btn_5_main_main_default.set_text_font(lv.font_simsun_16)
except AttributeError:
    try:
        style_main_btn_5_main_main_default.set_text_font(lv.font_montserrat_16)
    except AttributeError:
        style_main_btn_5_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_5_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_5
main_btn_5.add_style(style_main_btn_5_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_6 = lv.btn(main)
main_btn_6.set_pos(int(221),int(167))
main_btn_6.set_size(40,24)
main_btn_6.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_6_label = lv.label(main_btn_6)
main_btn_6_label.set_text("Send1")
main_btn_6.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_6_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_6_main_main_default
style_main_btn_6_main_main_default = lv.style_t()
style_main_btn_6_main_main_default.init()
style_main_btn_6_main_main_default.set_radius(5)
style_main_btn_6_main_main_default.set_bg_color(lv.color_make(0xcd,0x26,0xd9))
style_main_btn_6_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_6_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.HOR)
style_main_btn_6_main_main_default.set_bg_opa(255)
style_main_btn_6_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_6_main_main_default.set_border_width(0)
style_main_btn_6_main_main_default.set_border_opa(255)
style_main_btn_6_main_main_default.set_text_color(lv.color_make(0x00,0xff,0x2a))
try:
    style_main_btn_6_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_btn_6_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_btn_6_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_6_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_6
main_btn_6.add_style(style_main_btn_6_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)

main_btn_7 = lv.btn(main)
main_btn_7.set_pos(int(270),int(167))
main_btn_7.set_size(40,24)
main_btn_7.set_scrollbar_mode(lv.SCROLLBAR_MODE.OFF)
main_btn_7_label = lv.label(main_btn_7)
main_btn_7_label.set_text("Send2")
main_btn_7.set_style_pad_all(0, lv.STATE.DEFAULT)
main_btn_7_label.align(lv.ALIGN.CENTER,0,0)
# create style style_main_btn_7_main_main_default
style_main_btn_7_main_main_default = lv.style_t()
style_main_btn_7_main_main_default.init()
style_main_btn_7_main_main_default.set_radius(5)
style_main_btn_7_main_main_default.set_bg_color(lv.color_make(0xcd,0x26,0xd9))
style_main_btn_7_main_main_default.set_bg_grad_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_7_main_main_default.set_bg_grad_dir(lv.GRAD_DIR.HOR)
style_main_btn_7_main_main_default.set_bg_opa(255)
style_main_btn_7_main_main_default.set_border_color(lv.color_make(0x21,0x95,0xf6))
style_main_btn_7_main_main_default.set_border_width(0)
style_main_btn_7_main_main_default.set_border_opa(255)
style_main_btn_7_main_main_default.set_text_color(lv.color_make(0x00,0xff,0x2a))
try:
    style_main_btn_7_main_main_default.set_text_font(lv.font_simsun_14)
except AttributeError:
    try:
        style_main_btn_7_main_main_default.set_text_font(lv.font_montserrat_14)
    except AttributeError:
        style_main_btn_7_main_main_default.set_text_font(lv.font_montserrat_16)
style_main_btn_7_main_main_default.set_text_align(lv.TEXT_ALIGN.CENTER)

# add style for main_btn_7
main_btn_7.add_style(style_main_btn_7_main_main_default, lv.PART.MAIN|lv.STATE.DEFAULT)




# content from custom.py

# Load the default screen
lv.scr_load(load)

while SDL.check():
    time.sleep_ms(5)
