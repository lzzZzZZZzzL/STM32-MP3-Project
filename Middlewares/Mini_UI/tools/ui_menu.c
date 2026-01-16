#include "mini_ui.h"

#include "my_rtc.h"
#include "app_main.h"


/*********** 节点声明 ***********/
const UiMenuItem ui_1;
static const UiMenuItem ui_1_1;
static const UiMenuItem ui_1_2;
static const UiMenuItem ui_1_2_1;
static const UiMenuItem ui_1_3;
static const UiMenuItem ui_1_3_1;
static const UiMenuItem ui_1_4;
static const UiMenuItem ui_1_4_1;
static const UiMenuItem ui_1_5;
static const UiMenuItem ui_1_5_1;
static const UiMenuItem ui_1_5_1_1;
static const UiMenuItem ui_1_5_1_2;
static const UiMenuItem ui_1_5_1_3;
static const UiMenuItem ui_1_5_1_4;
static const UiMenuItem ui_1_5_1_5;
static const UiMenuItem ui_1_5_1_6;
static const UiMenuItem ui_1_5_1_7;
static const UiMenuItem ui_1_5_2;
static const UiMenuItem ui_1_5_2_1;
static const UiMenuItem ui_1_5_2_2;
static const UiMenuItem ui_1_5_2_3;
static const UiMenuItem ui_1_5_2_4;
static const UiMenuItem ui_1_5_3;
static const UiMenuItem ui_1_5_3_1;
static const UiMenuItem ui_1_5_3_2;
static const UiMenuItem ui_1_5_4;
static const UiMenuItem ui_1_5_5;

/*********** 孩子声明 ***********/
static const UiMenuItem *const ui_1_children[];
static const UiMenuItem *const ui_1_2_children[];
static const UiMenuItem *const ui_1_3_children[];
static const UiMenuItem *const ui_1_4_children[];
static const UiMenuItem *const ui_1_5_children[];
static const UiMenuItem *const ui_1_5_1_children[];
static const UiMenuItem *const ui_1_5_2_children[];
static const UiMenuItem *const ui_1_5_3_children[];

/*********** 滑条声明 ***********/
static const UiSlider ui_1_5_1_1_slider;
static const UiSlider ui_1_5_1_2_slider;
static const UiSlider ui_1_5_1_3_slider;
static const UiSlider ui_1_5_1_4_slider;
static const UiSlider ui_1_5_1_5_slider;
static const UiSlider ui_1_5_1_6_slider;
static const UiSlider ui_1_5_1_7_slider;
static const UiSlider ui_1_5_2_1_slider;
static const UiSlider ui_1_5_3_2_slider;

/*********** 选择器声明 ***********/
static const UiSelector ui_1_5_2_2_selector;
static const UiSelector ui_1_5_2_3_selector;
static const UiSelector ui_1_5_2_4_selector;
static const UiSelector ui_1_5_3_1_selector;

/*********** 文件浏览器声明 ***********/
static const UiFileBrowser ui_1_2_fb;
static const UiFileBrowser ui_1_2_1_fb;
static const UiFileBrowser ui_1_3_fb;
static const UiFileBrowser ui_1_3_1_fb;
static const UiFileBrowser ui_1_4_fb;
static const UiFileBrowser ui_1_4_1_fb;

/*********** 外部回调 ***********/
extern void ui_user_clock(void *arg);
extern void ui_play_music(void *arg);
extern void ui_read_txt(void *arg);
extern void ui_study_vocab(void *arg);
extern void ui_rtc_set_year(void *arg);
extern void ui_rtc_set_month(void *arg);
extern void ui_rtc_set_day(void *arg);
extern void ui_rtc_set_week(void *arg);
extern void ui_rtc_set_hour(void *arg);
extern void ui_rtc_set_min(void *arg);
extern void ui_rtc_set_sec(void *arg);
extern void ui_oled_set_contrast(void *arg);
extern void ui_oled_set_resverse(void *arg);
extern void ui_oled_set_x(void *arg);
extern void ui_oled_set_y(void *arg);
extern void ui_audio_out_way(void *arg);
extern void audio_volume(void *arg);
extern void config_save(void *arg);
extern void config_reset(void *arg);

static const UiMenuItem *const ui_1_children[]={
    &ui_1_1,
    &ui_1_2,
    &ui_1_3,
    &ui_1_4,
    &ui_1_5,
};

static const UiMenuItem ui_1={
    .name="root",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=NULL,
    .parent=NULL,
    .child_num=5,
    .children=ui_1_children,
};

static const UiMenuItem ui_1_1={
    .name="时钟",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=ui_user_clock,
    .parent=&ui_1,
    .child_num=0,
    .children=NULL,
};

static UiFileBrowserVars ui_1_2_fb_var={0};
static const UiFileBrowser ui_1_2_fb={
    .var=&ui_1_2_fb_var,
};

static const UiMenuItem *const ui_1_2_children[]={
    &ui_1_2_1,
};

static const UiMenuItem ui_1_2={
    .name="音乐",
    .comp_type=UI_COMP_FILE_BROWSER,
    .comp=(void *)&ui_1_2_fb,
    .handler=ui_play_music,
    .parent=&ui_1,
    .child_num=1,
    .children=ui_1_2_children,
};

static UiFileBrowserVars ui_1_2_1_fb_var={0};
static const UiFileBrowser ui_1_2_1_fb={
    .var=&ui_1_2_1_fb_var,
};

static const UiMenuItem ui_1_2_1={
    .name="文件浏览",
    .comp_type=UI_COMP_FILE_BROWSER,
    .comp=(void *)&ui_1_2_1_fb,
    .handler=ui_play_music,
    .parent=&ui_1_2,
    .child_num=0,
    .children=NULL,
};

static UiFileBrowserVars ui_1_3_fb_var={0};
static const UiFileBrowser ui_1_3_fb={
    .var=&ui_1_3_fb_var,
};

static const UiMenuItem *const ui_1_3_children[]={
    &ui_1_3_1,
};

static const UiMenuItem ui_1_3={
    .name="阅读",
    .comp_type=UI_COMP_FILE_BROWSER,
    .comp=(void *)&ui_1_3_fb,
    .handler=ui_read_txt,
    .parent=&ui_1,
    .child_num=1,
    .children=ui_1_3_children,
};

static UiFileBrowserVars ui_1_3_1_fb_var={0};
static const UiFileBrowser ui_1_3_1_fb={
    .var=&ui_1_3_1_fb_var,
};

static const UiMenuItem ui_1_3_1={
    .name="文件浏览",
    .comp_type=UI_COMP_FILE_BROWSER,
    .comp=(void *)&ui_1_3_1_fb,
    .handler=ui_read_txt,
    .parent=&ui_1_3,
    .child_num=0,
    .children=NULL,
};

static UiFileBrowserVars ui_1_4_fb_var={0};
static const UiFileBrowser ui_1_4_fb={
    .var=&ui_1_4_fb_var,
};

static const UiMenuItem *const ui_1_4_children[]={
    &ui_1_4_1,
};

static const UiMenuItem ui_1_4={
    .name="背单词",
    .comp_type=UI_COMP_FILE_BROWSER,
    .comp=(void *)&ui_1_4_fb,
    .handler=ui_study_vocab,
    .parent=&ui_1,
    .child_num=1,
    .children=ui_1_4_children,
};

static UiFileBrowserVars ui_1_4_1_fb_var={0};
static const UiFileBrowser ui_1_4_1_fb={
    .var=&ui_1_4_1_fb_var,
};

static const UiMenuItem ui_1_4_1={
    .name="文件浏览",
    .comp_type=UI_COMP_FILE_BROWSER,
    .comp=(void *)&ui_1_4_1_fb,
    .handler=ui_study_vocab,
    .parent=&ui_1_4,
    .child_num=0,
    .children=NULL,
};

static const UiMenuItem *const ui_1_5_children[]={
    &ui_1_5_1,
    &ui_1_5_2,
    &ui_1_5_3,
    &ui_1_5_4,
    &ui_1_5_5,
};

static const UiMenuItem ui_1_5={
    .name="系统设置",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=NULL,
    .parent=&ui_1,
    .child_num=5,
    .children=ui_1_5_children,
};

static const UiMenuItem *const ui_1_5_1_children[]={
    &ui_1_5_1_1,
    &ui_1_5_1_2,
    &ui_1_5_1_3,
    &ui_1_5_1_4,
    &ui_1_5_1_5,
    &ui_1_5_1_6,
    &ui_1_5_1_7,
};

static const UiMenuItem ui_1_5_1={
    .name="时间设置",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=NULL,
    .parent=&ui_1_5,
    .child_num=7,
    .children=ui_1_5_1_children,
};

static UiSliderVars ui_1_5_1_1_slider_var={0};
static const UiSlider ui_1_5_1_1_slider={
    .min=1970,
    .max=2100,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_1_slider_var,
};

static const UiMenuItem ui_1_5_1_1={
    .name="年份",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_1_slider,
    .handler=ui_rtc_set_year,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_1_2_slider_var={0};
static const UiSlider ui_1_5_1_2_slider={
    .min=1,
    .max=12,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_2_slider_var,
};

static const UiMenuItem ui_1_5_1_2={
    .name="月份",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_2_slider,
    .handler=ui_rtc_set_month,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_1_3_slider_var={0};
static const UiSlider ui_1_5_1_3_slider={
    .min=1,
    .max=31,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_3_slider_var,
};

static const UiMenuItem ui_1_5_1_3={
    .name="日期",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_3_slider,
    .handler=ui_rtc_set_day,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_1_4_slider_var={0};
static const UiSlider ui_1_5_1_4_slider={
    .min=1,
    .max=7,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_4_slider_var,
};

static const UiMenuItem ui_1_5_1_4={
    .name="星期",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_4_slider,
    .handler=ui_rtc_set_week,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_1_5_slider_var={0};
static const UiSlider ui_1_5_1_5_slider={
    .min=0,
    .max=23,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_5_slider_var,
};

static const UiMenuItem ui_1_5_1_5={
    .name="小时",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_5_slider,
    .handler=ui_rtc_set_hour,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_1_6_slider_var={0};
static const UiSlider ui_1_5_1_6_slider={
    .min=0,
    .max=59,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_6_slider_var,
};

static const UiMenuItem ui_1_5_1_6={
    .name="分钟",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_6_slider,
    .handler=ui_rtc_set_min,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_1_7_slider_var={0};
static const UiSlider ui_1_5_1_7_slider={
    .min=0,
    .max=59,
    .step=1,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_1_7_slider_var,
};

static const UiMenuItem ui_1_5_1_7={
    .name="秒",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_1_7_slider,
    .handler=ui_rtc_set_sec,
    .parent=&ui_1_5_1,
    .child_num=0,
    .children=NULL,
};

static const UiMenuItem *const ui_1_5_2_children[]={
    &ui_1_5_2_1,
    &ui_1_5_2_2,
    &ui_1_5_2_3,
    &ui_1_5_2_4,
};

static const UiMenuItem ui_1_5_2={
    .name="屏幕设置",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=NULL,
    .parent=&ui_1_5,
    .child_num=4,
    .children=ui_1_5_2_children,
};

static UiSliderVars ui_1_5_2_1_slider_var={0};
static const UiSlider ui_1_5_2_1_slider={
    .min=0,
    .max=255,
    .step=10,
    .timeout_ms=1500,
    .unit="",
    .var=&ui_1_5_2_1_slider_var,
};

static const UiMenuItem ui_1_5_2_1={
    .name="亮度",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_2_1_slider,
    .handler=ui_oled_set_contrast,
    .parent=&ui_1_5_2,
    .child_num=0,
    .children=NULL,
};

static UiSelectorVars ui_1_5_2_2_selector_var={0};
static const UiSelector ui_1_5_2_2_selector={
    .options=(const char *const[]){"否","是"},
    .option_num=2,
    .timeout_ms=1500,
    .var=&ui_1_5_2_2_selector_var,
};

static const UiMenuItem ui_1_5_2_2={
    .name="反色",
    .comp_type=UI_COMP_SELECTOR,
    .comp=(void *)&ui_1_5_2_2_selector,
    .handler=ui_oled_set_resverse,
    .parent=&ui_1_5_2,
    .child_num=0,
    .children=NULL,
};

static UiSelectorVars ui_1_5_2_3_selector_var={0};
static const UiSelector ui_1_5_2_3_selector={
    .options=(const char *const[]){"否","是"},
    .option_num=2,
    .timeout_ms=1500,
    .var=&ui_1_5_2_3_selector_var,
};

static const UiMenuItem ui_1_5_2_3={
    .name="X反转",
    .comp_type=UI_COMP_SELECTOR,
    .comp=(void *)&ui_1_5_2_3_selector,
    .handler=ui_oled_set_x,
    .parent=&ui_1_5_2,
    .child_num=0,
    .children=NULL,
};

static UiSelectorVars ui_1_5_2_4_selector_var={0};
static const UiSelector ui_1_5_2_4_selector={
    .options=(const char *const[]){"否","是"},
    .option_num=2,
    .timeout_ms=1500,
    .var=&ui_1_5_2_4_selector_var,
};

static const UiMenuItem ui_1_5_2_4={
    .name="Y反转",
    .comp_type=UI_COMP_SELECTOR,
    .comp=(void *)&ui_1_5_2_4_selector,
    .handler=ui_oled_set_y,
    .parent=&ui_1_5_2,
    .child_num=0,
    .children=NULL,
};

static const UiMenuItem *const ui_1_5_3_children[]={
    &ui_1_5_3_1,
    &ui_1_5_3_2,
};

static const UiMenuItem ui_1_5_3={
    .name="音频设置",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=NULL,
    .parent=&ui_1_5,
    .child_num=2,
    .children=ui_1_5_3_children,
};

static UiSelectorVars ui_1_5_3_1_selector_var={0};
static const UiSelector ui_1_5_3_1_selector={
    .options=(const char *const[]){"喇叭","耳机"},
    .option_num=2,
    .timeout_ms=1500,
    .var=&ui_1_5_3_1_selector_var,
};

static const UiMenuItem ui_1_5_3_1={
    .name="输出方式",
    .comp_type=UI_COMP_SELECTOR,
    .comp=(void *)&ui_1_5_3_1_selector,
    .handler=ui_audio_out_way,
    .parent=&ui_1_5_3,
    .child_num=0,
    .children=NULL,
};

static UiSliderVars ui_1_5_3_2_slider_var={0};
static const UiSlider ui_1_5_3_2_slider={
    .min=0,
    .max=31,
    .step=1,
    .timeout_ms=2000,
    .unit="",
    .var=&ui_1_5_3_2_slider_var,
};

static const UiMenuItem ui_1_5_3_2={
    .name="默认音量",
    .comp_type=UI_COMP_SLIDER,
    .comp=(void *)&ui_1_5_3_2_slider,
    .handler=audio_volume,
    .parent=&ui_1_5_3,
    .child_num=0,
    .children=NULL,
};

static const UiMenuItem ui_1_5_4={
    .name="保存设置",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=config_save,
    .parent=&ui_1_5,
    .child_num=0,
    .children=NULL,
};

static const UiMenuItem ui_1_5_5={
    .name="恢复默认设置",
    .comp_type=UI_COMP_NONE,
    .comp=(void *)NULL,
    .handler=config_reset,
    .parent=&ui_1_5,
    .child_num=0,
    .children=NULL,
};

/*********** 菜单数据更新 ***********/
void ui_menu_data_update(void)
{
    ui_1_5_1_1_slider_var.current=rtc_time.year;
    ui_1_5_1_2_slider_var.current=rtc_time.month;
    ui_1_5_1_3_slider_var.current=rtc_time.day;
    ui_1_5_1_4_slider_var.current=rtc_time.week;
    ui_1_5_1_5_slider_var.current=rtc_time.hour;
    ui_1_5_1_6_slider_var.current=rtc_time.min;
    ui_1_5_1_7_slider_var.current=rtc_time.sec;
    ui_1_5_2_1_slider_var.current=flash_config.oled_ratio;
    ui_1_5_2_2_selector_var.current=flash_config.oled_invert;
    ui_1_5_2_3_selector_var.current=flash_config.oled_x_reverse;
    ui_1_5_2_4_selector_var.current=flash_config.oled_y_reverse;
    ui_1_5_3_1_selector_var.current=flash_config.audio_out_way;
    ui_1_5_3_2_slider_var.current=flash_config.music_volume;
}
