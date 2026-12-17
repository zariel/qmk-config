// Local adaptation by Chris Bannister, 2026-11-10.
// Copyright 2026 Mechboards
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "qp.h"
#include "painter/generic/qp_surface.h"

#define LCD_WIDTH 135

extern painter_device_t      lcd;
extern painter_device_t      surface;
extern painter_font_handle_t pixelify_14;
extern painter_font_handle_t pixelify_18;
extern painter_font_handle_t pixelify_24;

void display_init_kb(void);
bool display_init_user(void);
void display_task_kb(void);
bool display_task_user(void);
void drawtext_centered_recolor(painter_device_t device, uint16_t x, uint16_t y, uint8_t width, painter_font_handle_t font, const char *str, uint8_t hue_fg, uint8_t sat_fg, uint8_t val_fg, uint8_t hue_bg, uint8_t sat_bg, uint8_t val_bg);
