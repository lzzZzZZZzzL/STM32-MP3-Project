#ifndef __UI_CONFIG_H_
#define __UI_CONFIG_H_

// clang-format off

/* ---------------- 显示参数（沿用你已有宏） ---------------- */
#define SCREEN_W            128
#define SCREEN_H            64
#define UI_CHAR_W_7X12      7
#define UI_CHAR_H_7X12      12
#define UI_CHAR_W_6X8       6
#define UI_CHAR_H_6X8       8
#define UI_MAX_LINE         5
/* 通用布局参数 */
#define UI_MARGIN_X         8    /* 左右边距（像素）*/
#define UI_MARGIN_Y         16   /* 顶部区块的起始 Y（像素）*/
#define UI_BORDER_W         2    /* 边框线外扩宽度 */
#define UI_ROW_H            UI_CHAR_H_7X12
/* ---------------- 滑条样式 ----------------*/
#define SLIDER_X            (UI_MARGIN_X)
#define SLIDER_Y            (UI_MARGIN_Y)
#define SLIDER_INNER_X      (UI_MARGIN_X * 2)
#define SLIDER_BAR_Y        (UI_MARGIN_Y + 16)
#define SLIDER_BAR_H        8
#define SLIDER_W            (SCREEN_W - UI_MARGIN_X * 2)
#define SLIDER_H            (16 * 2 + 8)
/* ---------------- 选择器样式 ----------------*/
#define SELECTOR_X          (UI_MARGIN_X)
#define SELECTOR_Y          (UI_MARGIN_Y / 2)
#define SELECTOR_W          (SCREEN_W - UI_MARGIN_X * 2)
#define SELECTOR_H          (16 * 3)
/* ---------------- 滚动条样式 ----------------*/
#define SCROLLBAR_W         2
#define SCROLLBAR_X         (SCREEN_W - SCROLLBAR_W)

/* ---------------- 菜单深度 ---------------- */
#define UI_MAX_DEPTH        5

/* ---------------- 弹窗 ---------------- */
#define UI_POPUP_DEFAULT_MS 1000


/* ---------------- 文件浏览器 ---------------- */
#define UI_PATH_MAX             64 /* 文件路径最大长度  128*/
#define UI_FILENAME_MAX         32  /* 文件名最大长度 */

/* ---------------- 功能开关 ---------------- */
#define UI_FILE_BROWSER_EN  1// 开启文件浏览器（0 关闭 / 1 开启）


                  
#endif
