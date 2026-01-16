/**
 ****************************************************************************************************
 * @file        mp3play.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2022-11-27
 * @brief       mp3解码 代码
 *              1, 支持16位单声道/立体声MP3的解码
 *              2, 支持CBR/VBR格式MP3解码
 *              3, 支持ID3V1和ID3V2标签解析
 *              4, 支持所有比特率(MP3最高是320Kbps)解码
 * @license     Copyright (c) 2022-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20221127
 * 第一次发布
 *
 ****************************************************************************************************
 */

#ifndef __MP3PLAY_H__
#define __MP3PLAY_H__

#include "stdint.h"

#include "ff.h"

#define MP3_VOL_MAX 31     /* 最大音量 */
#define MP3_TITSIZE_MAX 40 /* 歌曲名字最大长度 */
#define MP3_ARTSIZE_MAX 40 /* 歌曲名字最大长度 */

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
    uint8_t title[MP3_TITSIZE_MAX];  /* 歌曲名字 */
    uint8_t artist[MP3_ARTSIZE_MAX]; /* 艺术家名字 */
    uint32_t totsec;                 /* 整首歌时长,单位:秒 */
    uint32_t cursec;                 /* 当前播放时长 */

    uint32_t bitrate;    /* 比特率 */
    uint32_t samplerate; /* 采样率 */
    uint16_t outsamples; /* PCM输出数据量大小(以16位为单位),单声道MP3,则等于实际输出*2(方便DAC输出) */

    uint32_t datastart; /* 数据帧开始的位置(在文件里面的偏移) */
} __mp3ctrl;

typedef __packed struct
{
    /* 2个dac解码的BUF */
    uint16_t *buf1;
    uint16_t *buf2;
    uint16_t *tbuf;          /* 零时数组 */
    FIL *file;               /* 音频文件指针 */
    volatile uint8_t status; /* bit0:0,结束播放;1,开启播放 */
                             /* bit1:0,暂停播放;1,继续播放 */
                             /* bit2:0:DMA 发送 buf1 完成    1:发送中 */
                             /* bit3:0:DMA 发送 buf2 完成    1:发生中 */
                             /* bit4:当前 DMA 发送 buf 号   */
                             /* bit5:当前填充 buf 号    */
                             /* bit6:0,无动作;1,请求终止播放(但是不删除音频播放任务),处理完成后,播放任务自动清零该位 */
                             /* bit7:0,音频播放任务已删除/请求删除;1,音频播放任务正在运行(允许继续执行) */
} MP3_Data;

extern __mp3ctrl *mp3ctrl;

/**
 * @brief       播放一曲MP3音乐
 * @param       pname           : MP3文件路径
 * @retval      0,正常播放完成
 *              [b7]:0,正常状态;1,错误状态
 *              [b6:0]:b7=0时,表示操作码
 *                     b7=1时,表示有错误(这里不判定具体错误,0X80~0XFF,都算是错误)
 */
uint8_t mp3_play_song(uint8_t *fname);

/**
 * @breif   设置音量
 * @param   volume:音量大小
 * @retval  无
 */
void mp3_play_set_volume(uint8_t volume);

/**
 * @breif   设置播放状态
 * @param   state:播放状态
 * @note    1:开始播放 2:停止播放 3:恢复播放 4:暂停播放 5:音量加 6:音量减 7:快进 8:快退
 * @retval  无
 */
void mp3_set_state(uint8_t state);

/**
 * @breif   mp3获取歌曲信息
 * @param   index:歌曲信息索引
 * @note    1:歌曲名  2:歌手名 3:总时长 4:码率 5:采样率 6:当前播放时长 7:音量 8:播放状态{0:暂停 1:播放中} 9:播放状态{0:停止 1:播放}
 * @retval  无
 */
uint32_t mp3_get_info_data(uint8_t index);

/******************************************用户配置区******************************************/

#include "main.h"

#include "mp3dec.h"
#include "ff.h"

#include "FreeRTOS.h"
#include "task.h"

#include "debug.h"

#include "app_main.h"

#include "tim.h"
//#include "dac.h"
#include "i2s.h"

#define MP3_DECODE_TIME 3    /* 解码一帧间隔,单位ms */
#define MP3_FILE_BUF_SZ 2304 /* MP3解码时,文件buf大小(最小一帧数据长度) */

#define mp3_malloc(byte_size) pvPortMalloc(byte_size)
#define mp3_free(p) vPortFree(p)

#define mp3_delay_ms(ms) vTaskDelay(ms)

#define mp3_log(...) debug_printf(##__VA_ARGS__)

static void MP3_PLAY_START(void)
{
//  debug_printf("MP3_PLAY_START 1\r\n");
  /* 1. 打开外设时钟*/
    __HAL_RCC_SPI3_CLK_ENABLE();
    __HAL_RCC_DMA2_CLK_ENABLE();   // DMA2_Channel2 对应 I2S3_TX
//debug_printf("MP3_PLAY_START 2\r\n");
    /* 2. 重新初始化 I2S（寄存器、GPIO、DMA 一次到位） */
    HAL_I2S_Init(&hi2s3);
//debug_printf("MP3_PLAY_START 3\r\n");
    /* 3. 拉高功放 EN，给 20 ms 稳定时间 */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);  // 你板子是 PB2
    mp3_delay_ms(20);
//debug_printf("MP3_PLAY_START 4\r\n");
}

static void MP3_PLAY_STOP(void)
{
//  debug_printf("MP3_PLAY_STOP 1\r\n");
  /* 1. 停 DMA，防止再进中断 */
    HAL_I2S_DMAStop(&hi2s3);
//debug_printf("MP3_PLAY_STOP 2\r\n");
    /* 2. 拉低功放 EN，立即静音 */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);
//debug_printf("MP3_PLAY_STOP 3\r\n");
    /* 3. 可选：关闭 I2S 外设时钟省电 */
    HAL_I2S_DeInit(&hi2s3);
    __HAL_RCC_SPI3_CLK_DISABLE();
//  debug_printf("MP3_PLAY_STOP 4\r\n");
}

static void MP3_PLAY_SEND(uint16_t *buf, uint16_t len)
{
  HAL_I2S_Transmit_DMA(&hi2s3, (uint16_t *)&buf[0], len);
}

static void MP3_SET_FREQ(uint32_t fre)
{
  extern I2S_HandleTypeDef hi2s3;
  HAL_I2S_DeInit(&hi2s3);
  hi2s3.Instance = SPI3;
  hi2s3.Init.Mode = I2S_MODE_MASTER_TX;
  hi2s3.Init.Standard = I2S_STANDARD_PHILIPS;
  hi2s3.Init.DataFormat = I2S_DATAFORMAT_16B;
  hi2s3.Init.MCLKOutput = I2S_MCLKOUTPUT_ENABLE;
  if (fre == 48000)
      hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_48K;
  else if (fre == 44100)
      hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_44K;
  else if (fre == 32000)
      hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_32K;
  else if (fre == 22050)
      hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_22K;
  else if (fre == 16000)
      hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_16K;
  else if (fre == 8000)
      hi2s3.Init.AudioFreq = I2S_AUDIOFREQ_8K;
  hi2s3.Init.CPOL = I2S_CPOL_LOW;
  if (HAL_I2S_Init(&hi2s3) != HAL_OK)
  {
      Error_Handler();
  }
  
}

#define MP3_PCM_DATA_TX_CALLBACK_FUN1   void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
#define MP3_PCM_DATA_TX_CALLBACK_FUN2   void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)


/******************************************用户配置区******************************************/

#endif
