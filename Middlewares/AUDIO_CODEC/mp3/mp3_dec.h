#ifndef __MP3_DEC_H__
#define __MP3_DEC_H__

/* =========================== 用户配置 =========================== */


#include "Middlewares/FREERTOS/include/FreeRTOS.h"
#include "Middlewares/FREERTOS/include/task.h"
#include "System/DEBUG/debug.h"

#define MP3_LOG(...)        debug_printf(__VA_ARGS__)
static inline void *MP3_MALLOC(size_t size)
{
    return pvPortMalloc(size);
}

static inline void MP3_FREE(void *ptr)
{
    vPortFree(ptr);
}  

/* =========================== 外部声明 =========================== */

#include "stdint.h"

/* ID3V1 标签 */
typedef __packed struct
{
    uint8_t id[3];       /* ID,TAG三个字母 */
    uint8_t title[30];   /* 歌曲名字 */
    uint8_t artist[30];  /* 艺术家名字 */
    uint8_t year[4];     /* 年代 */
    uint8_t comment[30]; /* 备注 */
    uint8_t genre;       /* 流派 */
} ID3V1_Tag;

/* ID3V2 标签头 */
typedef __packed struct
{
    uint8_t id[3];    /* ID */
    uint8_t mversion; /* 主版本号 */
    uint8_t sversion; /* 子版本号 */
    uint8_t flags;    /* 标签头标志 */
    uint8_t size[4];  /* 标签信息大小(不包含标签头10字节).所以,标签大小=size+10 */
} ID3V2_TagHead;

/* ID3V2.3 版本帧头 */
typedef __packed struct
{
    uint8_t id[4];   /* 帧ID */
    uint8_t size[4]; /* 帧大小 */
    uint16_t flags;  /* 帧标志 */
} ID3V23_FrameHead;

/* MP3 Xing帧信息(没有全部列出来,仅列出有用的部分) */
typedef __packed struct
{
    uint8_t id[4];     /* 帧ID,为Xing/Info */
    uint8_t flags[4];  /* 存放标志 */
    uint8_t frames[4]; /* 总帧数 */
    uint8_t fsize[4];  /* 文件总大小(不包含ID3) */
} MP3_FrameXing;

/* MP3 VBRI帧信息(没有全部列出来,仅列出有用的部分) */
typedef __packed struct
{
    uint8_t id[4];      /* 帧ID,为Xing/Info */
    uint8_t version[2]; /* 版本号 */
    uint8_t delay[2];   /* 延迟 */
    uint8_t quality[2]; /* 音频质量,0~100,越大质量越好 */
    uint8_t fsize[4];   /* 文件总大小 */
    uint8_t frames[4];  /* 文件总帧数 */
} MP3_FrameVBRI;

/* MP3控制结构体 */
typedef __packed struct
{
    uint8_t title[40];  /* 歌曲名字 */
    uint8_t artist[40]; /* 艺术家名字 */
    uint32_t totsec;    /* 整首歌时长,单位:秒 */
    uint32_t cursec;    /* 当前播放时长 */

    uint32_t bitrate;    /* 比特率 */
    uint32_t samprate; /* 采样率 */
    uint16_t outsamples; /* PCM输出数据量大小*/
    uint8_t nChans;      /* 声道数 */

    uint32_t offset; /* 数据帧开始的位置(在文件里面的偏移) */
} mp3_decoder_info_t;

extern mp3_decoder_info_t *mp3_decoder_info;

/**
 * @brief       MP3解码器初始化
 * @param       void
 * @retval      0, 正常
 *              其他, 失败
 */
uint8_t mp3_decoder_init(void);

/**
 * @brief       MP3解码器反初始化
 * @param       void
 * @retval      0, 正常
 *              其他, 失败
 */
uint8_t mp3_decoder_deinit(void);

/**
 * @brief       解析ID3V1
 * @param       buf             : 输入数据缓存区(大小固定是128字节)
 * @param       pctrl           : MP3控制器
 * @retval      0, 正常
 *              其他, 失败
 */
uint8_t mp3_id3v1_decode(uint8_t *buf, mp3_decoder_info_t *info);

/**
 * @brief       解析ID3V2
 * @param       buf             : 输入数据缓存区(大小固定是128字节)
 * @param       size            : 数据大小
 * @param       info           : MP3控制器
 * @retval      0, 正常
 *              其他, 失败
 */
uint8_t mp3_id3v2_decode(uint8_t *buf, uint32_t size, mp3_decoder_info_t *info);

/**
 * @brief       获取MP3参数
 * @param       buf            : MP3数据缓存区
 * @param       buf_len        : 输入数据缓存区大小
 * @param       objsize        : 文件大小,用于CBR计算总时长
 * @param       info           : MP3控制器
 * @retval      0: 成功 1: 参数错误 2: 未找到同步字 3: 获取帧信息失败
 */
uint8_t mp3_get_params(uint8_t *buf, uint32_t buf_len, uint32_t objsize, mp3_decoder_info_t *info);

/**
 * @brief       MP3解码一帧数据
 * @param       buf            : 输入数据缓存区
 * @param       buf_len        : 输入数据缓存区大小(默认418字节)
 * @param       pcm            : 输出PCM数据缓存区(默认大小2304*2字节)
 * @param       bytesLeft      : 输入数据缓存区剩余大小
 * @param       info           : MP3控制器
 * @retval      0: 成功 1: 参数错误 2: 未找到同步字 3: 解码失败
 */
uint8_t mp3_decoder_data(uint8_t *buf, uint32_t buf_len, int16_t *pcm, int16_t *bytesLeft, mp3_decoder_info_t *info);

#endif
