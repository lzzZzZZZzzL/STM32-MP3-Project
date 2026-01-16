/**
 ****************************************************************************************************
 * @file        mini_ui.c
 * @author      B站 零壹工坊
 * @version     V1.0
 * @date        2025-10-13
 * @brief       oled 多级菜单
 *              1, 支持滑动条
 *              2, 支持选择器
 *              3, 支持文件浏览器
 *              4, 支持弹窗
 ****************************************************************************************************
 * @attention
 * 在线视频教程:https://www.bilibili.com/video/BV1CU4tzqEKF/?pop_share=1&vd_source=27be36780bb298abdfc02d99a2ca011c
 * 开源地址:https://gitee.com/Wang2869902214/Mini_UI.git
 * 
 * 版本说明：
 * V1.0 2025-10-13  初始版本
 * 
 ****************************************************************************************************
 */
#include "mini_ui.h"
#include "ui_config.h"
#include "ui_hal.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

extern const UiMenuItem ui_1;          /* 总入口 */
extern void ui_menu_data_update(void); /* 更新数据 */

static uint8_t ui_history[UI_MAX_DEPTH];  /* 菜单深度 */
static const UiMenuItem *ui_current_node; /* 当前节点 */
static uint8_t ui_select_idx;             /* 当前选中项 */
static uint8_t ui_page_start;             /* 当前页起始项 */
UiStateEnum mini_ui_state;                /* 当前状态 */
static UiStateEnum ui_last_state;

#if UI_FILE_BROWSER_EN
static char ui_fb_path[UI_PATH_MAX];
static char ui_fb_filenames[UI_MAX_LINE][UI_FILENAME_MAX]; // 文件名列表
#endif

// clang-format on

/* ---------------- 内部函数 ---------------- */

static void ui_menu_display(void)
{
    ui_clear();
    char tmp[16];
    ui_menu_data_update();                                       // 更新数据
    ui_page_start = (ui_select_idx / UI_MAX_LINE) * UI_MAX_LINE; // 计算当前页起始项

    for (uint8_t row = 0; row < UI_MAX_LINE; row++) // 画菜单项
    {
        uint8_t abs_idx = ui_page_start + row; // 计算绝对索引

        if (abs_idx >= ui_current_node->child_num) // 超出范围
            break;

        const UiMenuItem *it = ui_current_node->children[abs_idx];  // 获取菜单项
        snprintf(tmp, sizeof(tmp), "%d.%s", abs_idx + 1, it->name); // 生成显示字符串
        ui_show_string(8, row * UI_CHAR_H_7X12, tmp);               // 显示字符串

        if (it->comp_type == UI_COMP_SLIDER) // 滑条
        {
            const UiSlider *s = (const UiSlider *)it->comp;
            snprintf(tmp, sizeof(tmp), "%d%s", s->var->current, s->unit);
            ui_show_string(SCREEN_W - strlen(tmp) * UI_CHAR_W_7X12 - SCROLLBAR_W * 2, row * UI_CHAR_H_7X12, tmp);
        }
        else if (it->comp_type == UI_COMP_SELECTOR) // 选择器
        {
            const UiSelector *s = (const UiSelector *)it->comp;
            const char *txt = s->options[s->var->current];
            ui_show_string(SCREEN_W - strlen(txt) * UI_CHAR_W_7X12 - SCROLLBAR_W * 2, row * UI_CHAR_H_7X12, txt);
        }
    }

    const uint8_t total = ui_current_node->child_num; // 计算菜单项总数

    if (total > UI_MAX_LINE) // 画滚动条
    {
        const uint8_t bar_h = (UI_MAX_LINE * SCREEN_H) / total;
        const uint8_t bar_y = (ui_select_idx * (SCREEN_H - bar_h)) / (total - 1);
        ui_draw_rect(SCROLLBAR_X, bar_y, SCROLLBAR_W, bar_h, 1);
    }

    ui_show_string(0, (ui_select_idx - ui_page_start) * UI_CHAR_H_7X12, ">"); // 画箭头
}

static void ui_slider_draw(const UiSlider *s)
{
    const char *name = ui_current_node->children[ui_select_idx]->name; /* 获取当前项名称 */
    char tmp[16];

    ui_clear_area(UI_MARGIN_X - UI_BORDER_W, UI_MARGIN_Y, SCREEN_W - UI_MARGIN_X * 2 + UI_BORDER_W * 2, SLIDER_H); /* 清除背景 */

    uint16_t ratio = (uint32_t)(s->var->current - s->min) * (SCREEN_W - UI_MARGIN_X * 4) / (s->max - s->min); /* 计算滑块长度 */

    ui_draw_rect(SLIDER_INNER_X, SLIDER_BAR_Y, (SCREEN_W - UI_MARGIN_X * 4), SLIDER_BAR_H, 0); /* 画滑条 */
    ui_draw_rect(SLIDER_INNER_X, SLIDER_BAR_Y, ratio, SLIDER_BAR_H, 1);                        /* 画滑块 */
    ui_show_string(UI_MARGIN_X, UI_MARGIN_Y, name);                                            /* 画名称 */

    snprintf(tmp, sizeof(tmp), "%d%s", s->var->current, s->unit); /* 当前数值 */
    ui_show_string(SCREEN_W - strlen(tmp) * UI_CHAR_W_7X12 - UI_MARGIN_X, SLIDER_BAR_Y + SLIDER_BAR_H, tmp);
    snprintf(tmp, sizeof(tmp), "%d~%d%s", s->min, s->max, s->unit); /* 范围 */
    ui_show_string(UI_MARGIN_X, SLIDER_BAR_Y + SLIDER_BAR_H, tmp);

    ui_draw_rect(UI_MARGIN_X - UI_BORDER_W, UI_MARGIN_Y, SCREEN_W - UI_MARGIN_X * 2 + UI_BORDER_W * 2, SLIDER_H, 0); /* 画边框 */
}

static void ui_selector_draw(const UiSelector *s)
{
    char tmp[16];
    const uint8_t VIS_ROWS = 2;                                        /* 固定显示 2 行 */
    static uint8_t first = 0;                                          /* 窗口首行全局索引（静态，跨帧记忆） */
    const char *name = ui_current_node->children[ui_select_idx]->name; /* 获取当前项名称 */
    ui_clear_area(SELECTOR_X, SELECTOR_Y, SELECTOR_W, SELECTOR_H);     /* 清除背景 */
    ui_show_string(SELECTOR_X, SELECTOR_Y, name);

    snprintf(tmp, sizeof(tmp), "%d/%d", s->var->current + 1, s->option_num);
    ui_show_string(SCREEN_W - UI_MARGIN_X - strlen(tmp) * UI_CHAR_W_7X12, SELECTOR_Y, tmp); /* 画当前项索引 */

    if (s->var->current < first) /* 1. 处理“指针上移”越界 */
        first = s->var->current;

    else if (s->var->current >= first + VIS_ROWS) /* 2. 处理“指针下移”越界 */
        first = s->var->current - (VIS_ROWS - 1);

    for (uint8_t vis = 0; vis < VIS_ROWS; vis++)
    {
        uint8_t absIdx = first + vis; /* 计算绝对索引 */

        uint8_t y = SELECTOR_Y + UI_CHAR_H_7X12 + vis * UI_CHAR_H_7X12; /* 计算显示位置 */

        if (absIdx == s->var->current) /* 当前选中项 */
            ui_show_string(SELECTOR_X, y, ">");

        ui_show_string(SELECTOR_X + UI_MARGIN_X, y, s->options[absIdx]); /* 画选项 */
    }

    ui_draw_rect(SELECTOR_X, SELECTOR_Y, SELECTOR_W, UI_CHAR_H_7X12, 0); /* 最后画框 */
    ui_draw_rect(SELECTOR_X, SELECTOR_Y, SELECTOR_W, SELECTOR_H, 0);
}

#if UI_FILE_BROWSER_EN
static void ui_file_browser_display(UiFileBrowserVars *v)
{
    char ftext[26];                                                  // 文件名
    uint8_t total = v->file_total;                                   // 文件总数
    ui_clear_area(0, 0, UI_CHAR_W_7X12, SCREEN_H);                   // 清除指针
    ui_clear_area(SCREEN_W - SCROLLBAR_W, 0, SCROLLBAR_W, SCREEN_H); // 清除滚动条
    uint8_t is_update = (v->current_index == v->top_index || v->current_index - v->top_index < 0 || v->current_index - v->top_index == UI_MAX_LINE || v->current_index == total - 1);
    if (is_update) // 需要重新刷新
    {
        ui_clear();                                                    // 清屏
        v->top_index = (v->current_index / UI_MAX_LINE) * UI_MAX_LINE; // 计算当前页首行索引
        for (uint8_t i = 0; i < UI_MAX_LINE; i++)                      // 画文件列表
        {
            uint8_t idx = v->top_index + i; // 计算当前行索引

            if (idx >= total) // 超出范围
                break;

            ui_get_file_name(ui_fb_path, idx + 1, ui_fb_filenames[i]);            // 获取文件名
            snprintf(ftext, sizeof(ftext), "%d.%s", idx + 1, ui_fb_filenames[i]); // 拼接文件名
            ui_show_font_string(UI_CHAR_W_7X12, i * UI_CHAR_H_7X12, ftext);       // 显示文件名
        }
    }

    uint8_t rel = v->current_index - v->top_index; // 计算相对索引
    ui_show_string(0, rel * UI_CHAR_H_7X12, ">");  // 画指针

    if (total > UI_MAX_LINE) // 文件总数大于显示行数，则显示滚动条
    {
        uint8_t bar_h = (UI_MAX_LINE * SCREEN_H) / total;
        uint8_t bar_y = (v->current_index * (SCREEN_H - bar_h)) / (total - 1);
        ui_draw_rect(SCROLLBAR_X, bar_y, SCROLLBAR_W, bar_h, 1);
    }
}
#endif

/* ---------------- 弹窗显示 ---------------- */
static char ui_popup_text[26];
static uint32_t ui_popup_deadline_ms; /* 超时时间 */
static uint8_t ui_popup_return_state; /* 返回状态 */

static void ui_popup_draw(void)
{
    ui_clear_area(UI_MARGIN_X - UI_BORDER_W, UI_MARGIN_Y, SCREEN_W - UI_MARGIN_X * 2 + UI_BORDER_W * 2, SLIDER_H); /* 清除背景 */
    uint8_t text_w = strlen(ui_popup_text) * UI_CHAR_W_7X12;
    uint8_t x = (SCREEN_W >= text_w) ? ((SCREEN_W - text_w) / 2) : 8;                                                /* 文本居中 */
    uint8_t y = UI_MARGIN_Y + ((SLIDER_H - UI_CHAR_H_7X12) / 2);                                                     /* 文本居中 */
    ui_show_string(x, y, ui_popup_text);                                                                             /* 画文本 */
    ui_draw_rect(UI_MARGIN_X - UI_BORDER_W, UI_MARGIN_Y, SCREEN_W - UI_MARGIN_X * 2 + UI_BORDER_W * 2, SLIDER_H, 0); /* 画边框 */
}

static void ui_popup_loop(uint8_t msg)
{
    (void)msg;
    if (ui_get_tick() >= ui_popup_deadline_ms) // 超时
    {
        mini_ui_state = (UiStateEnum)ui_popup_return_state; // 返回之前的状态

        if (ui_popup_return_state == UI_STATE_MENU) // 返回菜单
        {
            ui_menu_display();
        }
#if UI_FILE_BROWSER_EN
        else if (ui_popup_return_state == UI_STATE_FILE_BROWSER) // 返回文件浏览器
        {
            UiFileBrowserVars *v = ((UiFileBrowser *)ui_current_node->children[ui_select_idx]->comp)->var;
            v->top_index = v->current_index; // 强制刷新
            ui_file_browser_display(v);
        }
#endif
    }
}

static void ui_menu_loop(uint8_t msg)
{
    switch (msg)
    {
    case UI_MSG_UP:
        if (ui_select_idx)
            ui_select_idx--;
        else
            ui_select_idx = ui_current_node->child_num - 1;

        ui_menu_display();
        break;
    case UI_MSG_DOWN:
        if (ui_select_idx + 1 < ui_current_node->child_num)
            ui_select_idx++;
        else
            ui_select_idx = 0;

        ui_menu_display();
        break;
    case UI_MSG_ENTER:
    {
        const UiMenuItem *it = ui_current_node->children[ui_select_idx];
        if (it->comp_type == UI_COMP_SLIDER) // 当前选中项是滑块
        {
            UiSlider *s = (UiSlider *)it->comp;
            s->var->last_ms = ui_get_tick();
            mini_ui_state = UI_STATE_SLIDER;
            ui_slider_draw(s);
        }
        else if (it->comp_type == UI_COMP_SELECTOR) // 当前选中项是选择器
        {
            UiSelector *s = (UiSelector *)it->comp;
            s->var->last_ms = ui_get_tick();
            mini_ui_state = UI_STATE_SELECTOR;
            ui_selector_draw(s);
        }
        else if (it->comp_type == UI_COMP_FILE_BROWSER) // 当前选中项是文件浏览器
        {
#if UI_FILE_BROWSER_EN
            UiFileBrowser *fb = (UiFileBrowser *)it->comp;
            fb->var->current_index = 0;
            fb->var->top_index = 0;
            fb->var->depth = 0;
            strcpy(ui_fb_path, "0:"); // 初始路径
            fb->var->file_total = ui_get_file_num(ui_fb_path);
            mini_ui_state = UI_STATE_FILE_BROWSER;
            ui_file_browser_display(fb->var);
#else
            mini_ui_show_popup("Content Empty", UI_POPUP_DEFAULT_MS, UI_STATE_MENU);
#endif
        }
        else if (it->child_num) // 当前选中项有子菜单
        {
            uint8_t depth = 0;
            const UiMenuItem *p = ui_current_node;
            while (p->parent)
            {
                depth++;
                p = p->parent;
            } /* 算深度 */
            ui_history[depth] = ui_select_idx; /* 记下当前索引 */
            ui_current_node = it;              /* 进入子菜单 */
            ui_select_idx = 0;                 /* 子菜单默认从 0 开始 */
            ui_page_start = 0;
            ui_menu_display();
        }
        else if (it->handler)
        {
            it->handler(0); /* 无组件，传 0 */
            if (mini_ui_state != UI_STATE_USER)
                mini_ui_show_popup("Success", UI_POPUP_DEFAULT_MS, UI_STATE_MENU);
        }
        else
        {
            /* 尾节点且无处理函数 */
            mini_ui_show_popup("Content Empty", UI_POPUP_DEFAULT_MS, UI_STATE_MENU);
        }
        break;
    }
    case UI_MSG_BACK:
        if (ui_current_node->parent) // 有父节点
        {
            ui_current_node = ui_current_node->parent; /* 回退到父节点 */
            uint8_t depth = 0;                         /* 算深度 */
            const UiMenuItem *p = ui_current_node;
            while (p->parent)
            {
                depth++;
                p = p->parent;
            }
            ui_select_idx = ui_history[depth];
        }
        else // 没有父节点，回到第一个
            ui_select_idx = 0;

        ui_menu_display();
        break;
    default:
        ui_menu_display();
        break;
    }
}

static void ui_slider_loop(uint8_t msg)
{
    const UiMenuItem *it = ui_current_node->children[ui_select_idx];
    UiSlider *s = (UiSlider *)it->comp;

    if (msg == UI_MSG_SLIDER_ADD && s->var->current <= s->max - s->step)
    {
        s->var->current += s->step;
        s->var->last_ms = ui_get_tick();
        ui_slider_draw(s);
    }
    else if (msg == UI_MSG_SLIDER_ADD)
    {
        s->var->current = s->max;
        s->var->last_ms = ui_get_tick();
        ui_slider_draw(s);
    }

    if (msg == UI_MSG_SLIDER_SUB && s->var->current >= s->min + s->step)
    {
        s->var->current -= s->step;
        s->var->last_ms = ui_get_tick();
        ui_slider_draw(s);
    }
    else if (msg == UI_MSG_SLIDER_SUB)
    {
        s->var->current = s->min;
        s->var->last_ms = ui_get_tick();
        ui_slider_draw(s);
    }

    if (msg == UI_MSG_SLIDER_OK || (ui_get_tick() - s->var->last_ms >= s->timeout_ms))
    {
        if (it->handler)
            it->handler((void *)&s->var->current);
        mini_ui_show_popup("Success", UI_POPUP_DEFAULT_MS, UI_STATE_MENU); /* 弹窗：执行成功 */
    }
}

static void ui_selector_loop(uint8_t msg)
{
    const UiMenuItem *it = ui_current_node->children[ui_select_idx];
    UiSelector *s = (UiSelector *)it->comp;

    if (msg == UI_MSG_SELECTOR_ADD)
    {
        if (s->var->current == 0)
            s->var->current = s->option_num - 1; // 循环
        else
            s->var->current--;

        s->var->last_ms = ui_get_tick();
        ui_selector_draw(s);
    }
    else if (msg == UI_MSG_SELECTOR_SUB)
    {
        if (s->var->current + 1 >= s->option_num)
            s->var->current = 0; // 循环
        else
            s->var->current++;

        s->var->last_ms = ui_get_tick();
        ui_selector_draw(s);
    }
    if (msg == UI_MSG_SELECTOR_OK || (ui_get_tick() - s->var->last_ms >= s->timeout_ms))
    {

        if (it->handler)
            it->handler((void *)&s->var->current);

        mini_ui_show_popup("Success", UI_POPUP_DEFAULT_MS, UI_STATE_MENU); /* 弹窗：执行成功 */
    }
}
#if UI_FILE_BROWSER_EN
static void ui_file_browser_loop(uint8_t msg)
{
    UiFileBrowserVars *v =
        ((UiFileBrowser *)ui_current_node->children[ui_select_idx]->comp)->var;

    switch (msg)
    {
    case UI_MSG_FILE_BROWSER_UP:
        if (v->current_index == 0)                // 已在最顶
            v->current_index = v->file_total - 1; // 跳到末尾
        else
            v->current_index--;
        ui_file_browser_display(v);
        break;

    case UI_MSG_FILE_BROWSER_DOWN:
        if (v->current_index + 1 == v->file_total) // 已在最底
            v->current_index = 0;                  // 跳到开头
        else
            v->current_index++;
        ui_file_browser_display(v);
        break;

    case UI_MSG_FILE_BROWSER_ENTER:
    {
        ui_enter_folder(ui_fb_path, v->current_index + 1); // 文件夹内文件数从 1 开始
        uint8_t is_file = ui_file_is_folder(ui_fb_path);   // 1=文件 0=文件夹
        uint8_t total = 0;
        total = ui_get_file_num(ui_fb_path); // 文件夹内文件数
        if (is_file == 0)                    /* 1. 是文件：执行回调 */
        {
            const UiMenuItem *it = ui_current_node->children[ui_select_idx];

            if (it->handler)
                it->handler(ui_fb_path);
            else
                mini_ui_show_popup("Content Empty", UI_POPUP_DEFAULT_MS, UI_STATE_FILE_BROWSER);

            ui_back_folder(ui_fb_path);
            v->file_total = ui_get_file_num(ui_fb_path);
        }
        else if (total) /* 2. 是文件夹：深度+1，从头显示子目录 */
        {
            /* 4. 是文件夹：深度+1，从头显示子目录 */
            v->history_idx[v->depth] = v->current_index; // 记录离开位置
            v->current_index = 0;
            v->top_index = 0;
            v->depth++;
            v->file_total = total;
            ui_file_browser_display(v);
        }
        else /* 3. 是空文件夹：提示并返回上一级 */
        {
            mini_ui_show_popup("Content Empty", UI_POPUP_DEFAULT_MS, UI_STATE_FILE_BROWSER);
            ui_back_folder(ui_fb_path);
        }
        break;
    }

    case UI_MSG_FILE_BROWSER_BACK:
        if (v->depth) /* 非根目录 */
        {
            ui_back_folder(ui_fb_path);                  // 返回上一级
            v->depth--;                                  // 深度-1
            v->current_index = v->history_idx[v->depth]; // 回到离开位置
            v->top_index = v->current_index;             // 强制整页对齐，保证一定重刷文件名
            v->file_total = ui_get_file_num(ui_fb_path); // 更新文件总数
            ui_file_browser_display(v);
        }
        else /* 根目录 */
        {
            mini_ui_state = UI_STATE_MENU;
            ui_menu_display();
        }
        break;
    }
}
#endif

static void (*ui_state_table[])(uint8_t msg) = {
    [UI_STATE_MENU] = ui_menu_loop,
    [UI_STATE_SLIDER] = ui_slider_loop,
    [UI_STATE_SELECTOR] = ui_selector_loop,
#if UI_FILE_BROWSER_EN
    [UI_STATE_FILE_BROWSER] = ui_file_browser_loop,
#endif
    [UI_STATE_POPUP] = ui_popup_loop,
    [UI_STATE_USER] = NULL, // 用户自定义状态
};

/* ---------------- 外部函数 ---------------- */

/**
 * @breif   初始化UI菜单
 * @param   无
 * @retval  无
 */
void mini_ui_init(void)
{
    ui_current_node = &ui_1;       // 当前节点
    ui_select_idx = 0;             // 当前节点下选中的子节点索引
    ui_page_start = 0;             // 当前节点下显示的子节点起始索引
    mini_ui_state = UI_STATE_MENU; // 当前状态
    ui_menu_display();
    ui_update();
}

/**
 * @breif   UI主循环
 * @param   无
 * @retval  无
 */
void mini_ui_main(uint8_t msg)
{
    if (ui_state_table[mini_ui_state])
        ui_state_table[mini_ui_state](msg); // 执行当前状态对应的循环函数
    ui_update();                            // 刷新显示
}

/**
 * @breif   设置用户自定义状态回调
 * @param   cb 回调函数
 * @retval  无
 */
void mini_ui_set_user_callback(void (*cb)(uint8_t msg))
{
    if (cb)
    {
        ui_clear();
        ui_last_state = mini_ui_state; // 记录上一次状态
        mini_ui_state = UI_STATE_USER;
        ui_state_table[UI_STATE_USER] = cb;
    }
}

/**
 * @breif   返回上一次UI状态
 * @param   无
 * @retval  无
 */
void mini_ui_set_last_state(void)
{
    mini_ui_state = ui_last_state;
    ui_state_table[UI_STATE_USER] = NULL;

    if (mini_ui_state == UI_STATE_MENU)
        ui_menu_display();
#if UI_FILE_BROWSER_EN
    else if (mini_ui_state == UI_STATE_FILE_BROWSER)
    {
        UiFileBrowserVars *v = ((UiFileBrowser *)ui_current_node->children[ui_select_idx]->comp)->var;
        v->top_index = v->current_index; // 强制整页对齐，保证一定重刷文件名
        ui_file_browser_display(v);
    }
#endif
}

/**
 * @breif   显示提示框
 * @param   text 提示文本
 * @param   timeout_ms 超时时间
 * @param   return_state 返回状态
 * @retval  无
 */
void mini_ui_show_popup(const char *text, uint16_t timeout_ms, uint8_t return_state)
{
    size_t n = strlen(text);
    if (n > sizeof(ui_popup_text) - 1)
        n = sizeof(ui_popup_text) - 1;
    memcpy(ui_popup_text, text, n);
    ui_popup_text[n] = '\0';

    ui_popup_return_state = return_state; // 返回状态
    ui_popup_deadline_ms = ui_get_tick() + timeout_ms;

    mini_ui_state = UI_STATE_POPUP;
    ui_popup_draw();
}
