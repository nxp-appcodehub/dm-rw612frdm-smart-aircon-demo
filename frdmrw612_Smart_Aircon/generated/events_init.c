/*
* Copyright 2025 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif

#include "ui_Aircon.h"
#include "custom.h"
#include "ui_Animations.h"

static void ui_Aircon_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_SCREEN_LOADED:
    {
        lv_obj_remove_flag(guider_ui.ui_Aircon_cont_panel, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_clip_corner(guider_ui.ui_Aircon_cont_panel, true, LV_PART_MAIN);
        lv_obj_set_style_opa(guider_ui.ui_Aircon_Aimg_Fan, LV_OPA_TRANSP, 0);
        lv_obj_set_style_opa(guider_ui.ui_Aircon_Aimg_Cool, LV_OPA_TRANSP, 0);
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Btn_TempUp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_aircon_update_temp(0, kAIRCON_TempUp);
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Btn_TempDown_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_aircon_update_temp(0, kAIRCON_TempDown);
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Btn_timerUp_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_aircon_update_timer(0,kAIRCON_TimerUp);
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Btn_timerDown_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_aircon_update_timer(0,kAIRCON_TimerDown);
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Roller_Mode_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_VALUE_CHANGED:
    {
        lv_obj_t * obj = lv_event_get_target(e);
        ui_aircon_set_mode(lv_roller_get_selected(obj));
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Btn_Swing_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        if (lv_obj_has_state(guider_ui.ui_Aircon_Btn_Swing, LV_STATE_CHECKED)) {
            ui_aircon_swing_anim(false, false);
        } else {
            lv_animimg_delete(guider_ui.ui_Aircon_Aimg_Swing);
        }
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Slider_FanMode_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_VALUE_CHANGED:
    {
        ui_aricon_set_fan_speed(lv_slider_get_value(guider_ui.ui_Aircon_Slider_FanMode));
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_Btn_Power_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        if (lv_obj_has_state(guider_ui.ui_Aircon_Btn_Power, LV_STATE_CHECKED)) {
            lv_obj_add_flag(guider_ui.ui_Aircon_Label_Mask, LV_OBJ_FLAG_HIDDEN);
            ui_aircon_swing_anim(true, false);
            lv_obj_fade_in(guider_ui.ui_Aircon_Aimg_Fan, 300, 0);
            if (lv_roller_get_selected(guider_ui.ui_Aircon_Roller_Mode) != 2) {
                lv_obj_fade_in(guider_ui.ui_Aircon_Aimg_Cool, 300, 0);
            }
        } else {
            lv_obj_remove_flag(guider_ui.ui_Aircon_Label_Mask, LV_OBJ_FLAG_HIDDEN);
            ui_aircon_swing_anim(false, true);
            lv_obj_fade_out(guider_ui.ui_Aircon_Aimg_Fan, 300, 0);
            lv_obj_fade_out(guider_ui.ui_Aircon_Aimg_Cool, 300, 0);
        }
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_btn_help_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_PRESSED:
    {
        lv_obj_remove_flag(guider_ui.ui_Aircon_msgbox_help, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(guider_ui.ui_Aircon_btn_close_help, LV_OBJ_FLAG_HIDDEN);
        break;
    }
    default:
        break;
    }
}

static void ui_Aircon_btn_close_help_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_PRESSED:
    {
        lv_obj_add_flag(guider_ui.ui_Aircon_btn_close_help, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(guider_ui.ui_Aircon_msgbox_help, LV_OBJ_FLAG_HIDDEN);
        break;
    }
    default:
        break;
    }
}

void events_init_ui_Aircon (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->ui_Aircon, ui_Aircon_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Btn_TempUp, ui_Aircon_Btn_TempUp_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Btn_TempDown, ui_Aircon_Btn_TempDown_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Btn_timerUp, ui_Aircon_Btn_timerUp_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Btn_timerDown, ui_Aircon_Btn_timerDown_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Roller_Mode, ui_Aircon_Roller_Mode_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Btn_Swing, ui_Aircon_Btn_Swing_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Slider_FanMode, ui_Aircon_Slider_FanMode_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_Btn_Power, ui_Aircon_Btn_Power_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_btn_help, ui_Aircon_btn_help_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->ui_Aircon_btn_close_help, ui_Aircon_btn_close_help_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}
