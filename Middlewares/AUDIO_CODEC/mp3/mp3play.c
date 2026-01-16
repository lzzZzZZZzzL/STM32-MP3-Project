/**
 ****************************************************************************************************
 * @file        mp3play.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.1
 * @date        2025-09-25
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
 * V1.1 20250925
 * 零壹工坊：减少ram占用
 *
 ****************************************************************************************************
 */

#include "mp3play.h"

#include "string.h"

__mp3ctrl *mp3ctrl; /* mp3控制结构体 */
MP3_Data *mp3data;  /* mp3数据结构体 */

static uint8_t mp3_volume = 15; /* mp3音量 */

static const uint16_t volume_gain[MP3_VOL_MAX + 1] = {
    0, 93, 111, 132, 158, 189, 226, 270, 323, 386, 462,
    552, 660, 789, 943, 1127, 1347, 1610, 1925, 2301, 2751,
    3288, 3930, 4698, 5616, 6713, 8025, 9592, 11466, 15200, 16000, 16384};

/**
 * @brief       MP3 DMA发送完成回调函数
 * @param       无
 * @retval      无
 */
void mp3_dma_tx_callback(void)
{
    if (mp3data->status & (1u << 4))
    {
        // mp3_log("use buf1 callback\r\n");
        mp3data->status &= ~(1u << 3);
    }
    else
    {
        // mp3_log("use buf2 callback\r\n");
        mp3data->status &= ~(1u << 2);
    }
    mp3data->status ^= (1u << 4);
}

/**
 * @brief       音量控制
 * @param       buf             : 输入数据缓存区
 * @param       size            : pcm数据量(16位为单位)
 * @retval      无
 */
void mp3_cal_volume(uint16_t *buf, uint16_t size)
{
    const int32_t gain = volume_gain[mp3_volume];
    int32_t value;
    for (uint16_t i = 0; i < size; i++)
    {
        value = ((int16_t)buf[i] * gain);
        value >>= 14;

        if (value > 32767)
            value = 32767;
        else if (value < -32768)
            value = -32768;
        
        buf[i] = value;
    }
}

/**
 * @brief       填充PCM数据到DAC
 * @param       buf             : PCM数据首地址
 * @param       size            : pcm数据量(16位为单位)
 * @param       nch             : 声道数(1,单声道,2立体声)
 * @retval      无
 */
void mp3_fill_buffer(uint16_t *buf, uint16_t size, uint8_t nch)
{
    mp3_cal_volume(buf, size);

    if (nch == 1)
    {

        /* 单声道：原地把 16-bit L 扩展成 32-bit L|L */
        uint16_t cnt = size;           /* 单声道样本数 */
        uint32_t *p = (uint32_t *)buf; /* 32-bit 视角 */
        int16_t *s = (int16_t *)buf;   /* 16-bit 视角 */

        while (cnt--) /* 从后往前 */
            p[cnt] = (uint16_t)s[cnt] | ((uint16_t)s[cnt] << 16);

        size *= 2; /* 现在每样本 32-bit */
    }

    if (mp3data->status & (1u << 5))
    {
        mp3data->status |= (1u << 3);
        while (mp3data->status & (1u << 2) && mp3data->status & (1u << 0))
            // mp3_log("a");
            ; /* 等 buf1 发完 */
    }
    else
    {
        mp3data->status |= (1u << 2);
        while (mp3data->status & (1u << 3) && mp3data->status & (1u << 0))
            // mp3_log("b");
            ; /* 等 buf2 发完 */
    }

    mp3data->status ^= (1u << 5);

    MP3_PLAY_SEND(buf, size);
}

/**
 * @brief       解析ID3V1
 * @param       buf             : 输入数据缓存区(大小固定是128字节)
 * @param       pctrl           : MP3控制器
 * @retval      0, 正常
 *              其他, 失败
 */
uint8_t mp3_id3v1_decode(uint8_t *buf, __mp3ctrl *pctrl)
{
    ID3V1_Tag *id3v1tag;
    id3v1tag = (ID3V1_Tag *)buf;

    if (strncmp("TAG", (char *)id3v1tag->id, 3) == 0) /* 是MP3 ID3V1 TAG */
    {
        if (id3v1tag->title[0])
            strncpy((char *)pctrl->title, (char *)id3v1tag->title, 30);

        if (id3v1tag->artist[0])
            strncpy((char *)pctrl->artist, (char *)id3v1tag->artist, 30);
    }
    else
        return 1;

    return 0;
}

/**
 * @brief       解析ID3V2
 * @param       buf             : 输入数据缓存区(大小固定是128字节)
 * @param       size            : 数据大小
 * @param       pctrl           : MP3控制器
 * @retval      0, 正常
 *              其他, 失败
 */
uint8_t mp3_id3v2_decode(uint8_t *buf, uint32_t size, __mp3ctrl *pctrl)
{
    ID3V2_TagHead *taghead;
    ID3V23_FrameHead *framehead;
    uint32_t t;
    uint32_t tagsize;    /* tag大小 */
    uint32_t frame_size; /* 帧大小 */
    taghead = (ID3V2_TagHead *)buf;

    if (strncmp("ID3", (const char *)taghead->id, 3) == 0) /* 存在ID3? */
    {
        tagsize = ((uint32_t)taghead->size[0] << 21) | ((uint32_t)taghead->size[1] << 14) | ((uint16_t)taghead->size[2] << 7) | taghead->size[3]; /* 得到tag 大小 */
        pctrl->datastart = tagsize;                                                                                                               /* 得到mp3数据开始的偏移量 */

        if (tagsize > size)
            tagsize = size; /* tagsize大于输入bufsize的时候,只处理输入size大小的数据 */

        if (taghead->mversion < 3)
        {
            mp3_log("not supported mversion!\r\n");
            return 1;
        }

        t = 10;

        while (t < tagsize)
        {
            framehead = (ID3V23_FrameHead *)(buf + t);
            frame_size = ((uint32_t)framehead->size[0] << 24) | ((uint32_t)framehead->size[1] << 16) | ((uint32_t)framehead->size[2] << 8) | framehead->size[3]; /* 得到帧大小 */

            if (strncmp("TT2", (char *)framehead->id, 3) == 0 || strncmp("TIT2", (char *)framehead->id, 4) == 0) /* 找到歌曲标题帧,不支持unicode格式!! */
            {
                strncpy((char *)pctrl->title, (char *)(buf + t + sizeof(ID3V23_FrameHead) + 1), ((frame_size - 1) < (40 - 1) ? (frame_size - 1) : (40 - 1)));
            }

            if (strncmp("TP1", (char *)framehead->id, 3) == 0 || strncmp("TPE1", (char *)framehead->id, 4) == 0) /* 找到歌曲艺术家帧 */
            {
                strncpy((char *)pctrl->artist, (char *)(buf + t + sizeof(ID3V23_FrameHead) + 1), ((frame_size - 1) < (40 - 1) ? (frame_size - 1) : (40 - 1)));
            }

            t += frame_size + sizeof(ID3V23_FrameHead);
        }
    }
    else
        pctrl->datastart = 0; /* 不存在ID3,mp3数据是从0开始 */

    return 0;
}

/**
 * @brief       获取MP3基本信息
 * @param       pname           : MP3文件路径
 * @param       pctrl           : MP3控制器
 * @param       buf             : buf缓存
 * @retval      0, 成功
 *              其他, 失败
 */
uint8_t mp3_get_info(uint8_t *pname, __mp3ctrl *pctrl, uint8_t *buf)
{
    HMP3Decoder decoder;
    MP3FrameInfo frame_info;
    MP3_FrameXing *fxing;
    MP3_FrameVBRI *fvbri;
    FIL *fmp3;
    uint32_t br;
    uint8_t res;
    int offset = 0;
    uint32_t p;
    short samples_per_frame; /* 一帧的采样个数 */
    uint32_t totframes;      /* 总帧数 */

    fmp3 = mp3_malloc(sizeof(FIL));
    if (fmp3 && buf) /* 内存申请成功 */
    {
        f_open(fmp3, (const TCHAR *)pname, FA_READ); /* 打开文件 */
        res = f_read(fmp3, (char *)buf, MP3_FILE_BUF_SZ, &br);

        if (res == 0) /* 读取文件成功,开始解析ID3V2/ID3V1以及获取MP3信息 */
        {
            mp3_id3v2_decode(buf, br, pctrl);                /* 解析ID3V2数据 */
            f_lseek(fmp3, fmp3->obj.objsize - 128);          /* 偏移到倒数128的位置 */
            f_read(fmp3, (char *)buf, 128, &br);             /* 读取128字节 */
            mp3_id3v1_decode(buf, pctrl);                    /* 解析ID3V1数据 */
            decoder = MP3InitDecoder();                      /* MP3解码申请内存 */
            f_lseek(fmp3, pctrl->datastart);                 /* 偏移到数据开始的地方 */
            f_read(fmp3, (char *)buf, MP3_FILE_BUF_SZ, &br); /* 读取5K字节mp3数据 */
            offset = MP3FindSyncWord(buf, br);               /* 查找帧同步信息 */

            if (offset >= 0 && MP3GetNextFrameInfo(decoder, &frame_info, &buf[offset]) == 0) /* 找到帧同步信息了,且下一阵信息获取正常 */
            {
                p = offset + 4 + 32;
                fvbri = (MP3_FrameVBRI *)(buf + p);

                if (strncmp("VBRI", (char *)fvbri->id, 4) == 0) /* 存在VBRI帧(VBR格式) */
                {
                    if (frame_info.version == MPEG1)
                        samples_per_frame = 1152; /* MPEG1,layer3每帧采样数等于1152 */
                    else
                        samples_per_frame = 576; /* MPEG2/MPEG2.5,layer3每帧采样数等于576 */

                    totframes = ((uint32_t)fvbri->frames[0] << 24) | ((uint32_t)fvbri->frames[1] << 16) | ((uint16_t)fvbri->frames[2] << 8) | fvbri->frames[3]; /* 得到总帧数 */
                    pctrl->totsec = totframes * samples_per_frame / frame_info.samprate;                                                                        /* 得到文件总长度 */
                }
                else /* 不是VBRI帧,尝试是不是Xing帧(VBR格式) */
                {
                    if (frame_info.version == MPEG1) /* MPEG1 */
                    {
                        p = frame_info.nChans == 2 ? 32 : 17;
                        samples_per_frame = 1152; /* MPEG1,layer3每帧采样数等于1152 */
                    }
                    else
                    {
                        p = frame_info.nChans == 2 ? 17 : 9;
                        samples_per_frame = 576; /* MPEG2/MPEG2.5,layer3每帧采样数等于576 */
                    }

                    p += offset + 4;
                    fxing = (MP3_FrameXing *)(buf + p);

                    if (strncmp("Xing", (char *)fxing->id, 4) == 0 || strncmp("Info", (char *)fxing->id, 4) == 0) /* 是Xng帧 */
                    {
                        if (fxing->flags[3] & 0X01) /* 存在总frame字段 */
                        {
                            totframes = ((uint32_t)fxing->frames[0] << 24) | ((uint32_t)fxing->frames[1] << 16) | ((uint16_t)fxing->frames[2] << 8) | fxing->frames[3]; /* 得到总帧数 */
                            pctrl->totsec = totframes * samples_per_frame / frame_info.samprate;                                                                        /* 得到文件总长度 */
                        }
                        else /* 不存在总frames字段 */
                        {
                            pctrl->totsec = fmp3->obj.objsize / (frame_info.bitrate / 8);
                        }
                    }
                    else /* CBR格式,直接计算总播放时间 */
                    {
                        pctrl->totsec = fmp3->obj.objsize / (frame_info.bitrate / 8);
                    }
                }

                pctrl->bitrate = frame_info.bitrate;          /* 得到当前帧的码率 */
                mp3ctrl->samplerate = frame_info.samprate;    /* 得到采样率. */
                mp3ctrl->outsamples = frame_info.outputSamps; /* 输出PCM数据量大小 */
            }
            else
                res = 0XFE; /* 未找到同步帧 */

            MP3FreeDecoder(decoder); /* 释放内存 */
        }
        f_close(fmp3);
    }
    else
        res = 0XFF;
    mp3_free(fmp3);
    return res;
}

/**
 * @brief       得到当前播放时间
 * @param       fx              : 文件指针
 * @param       mp3x            : mp3播放控制器
 * @retval      无
 */
void mp3_get_curtime(FIL *fx, __mp3ctrl *mp3x)
{
    uint64_t fpos = 0;

    if (fx->fptr > mp3x->datastart)
        fpos = fx->fptr - mp3x->datastart;                                    /* 得到当前文件播放到的地方 */
    mp3x->cursec = fpos * mp3x->totsec / (fx->obj.objsize - mp3x->datastart); /* 当前播放到第多少秒了? */
}

/**
 * @brief       mp3文件快进快退函数
 * @param       pos             : 需要定位到的文件位置
 * @retval      当前文件位置(即定位后的结果)
 */
uint64_t mp3_file_seek(uint64_t pos)
{
    if (pos > mp3data->file->obj.objsize)
    {
        pos = mp3data->file->obj.objsize;
    }

    f_lseek(mp3data->file, pos);
    return mp3data->file->fptr;
}

/**
 * @brief       播放一曲MP3音乐
 * @param       pname           : MP3文件路径
 * @retval      0,正常播放完成d
 *              [b7]:0,正常状态;1,错误状态
 *              [b6:0]:b7=0时,表示操作码
 *                     b7=1时,表示有错误(这里不判定具体错误,0X80~0XFF,都算是错误)
 */
uint8_t mp3_play_song(uint8_t *fname)
{
    static uint8_t mp3_locked = 0;
    if (mp3_locked) return 0x80;   // 直接拒掉
    mp3_locked = 1;
  
    HMP3Decoder mp3decoder = 0;
    MP3FrameInfo mp3frameinfo;
    uint8_t res;
    uint8_t *buffer;   /* 输入buffer */
    uint8_t *readptr;  /* MP3解码读指针 */
    int offset = 0;    /* 偏移量 */
    int outofdata = 0; /* 超出数据范围 */
    int bytesleft = 0; /* buffer还剩余的有效数据 */
    uint32_t br = 0;
    int err = 0;
    uint16_t *temp_buf;
    mp3ctrl = mp3_malloc(sizeof(__mp3ctrl));
    mp3data = mp3_malloc(sizeof(MP3_Data));
    mp3data->file = (FIL *)mp3_malloc(sizeof(FIL));
    mp3data->buf1 = mp3_malloc(MP3_FILE_BUF_SZ * 2);
    mp3data->buf2 = mp3_malloc(MP3_FILE_BUF_SZ * 2);
    if (!mp3ctrl || !mp3data->file || !mp3data->buf1 || !mp3data->buf2) /* 内存申请失败 */
    {
        mp3_free(mp3ctrl);
        mp3_free(mp3data->file);
        mp3_free(mp3data->buf1);
        mp3_free(mp3data->buf2);
        return 0; /* 错误 */
    }
    temp_buf = mp3data->buf1;
    memset(mp3data->buf1, 0, 2304);        /* 数据清零 */
    memset(mp3data->buf2, 0, 2304);        /* 数据清零 */
    memset(mp3ctrl, 0, sizeof(__mp3ctrl)); /* 数据清零 */
    mp3data->status = 0;                   /* 播放状态清零 */
    res = mp3_get_info(fname, mp3ctrl, (uint8_t *)temp_buf);
    mp3_log("mp3_get_info res:%d\r\n", res);
    if (res == 0)
    {
        mp3_log("     title:%s\r\n", mp3ctrl->title);
        mp3_log("    artist:%s\r\n", mp3ctrl->artist);
        mp3_log("   bitrate:%dbps\r\n", mp3ctrl->bitrate);
        mp3_log("samplerate:%d\r\n", mp3ctrl->samplerate);
        mp3_log("  totalsec:%d\r\n", mp3ctrl->totsec);

        mp3decoder = MP3InitDecoder();                       /* MP3解码申请内存 */
        res = f_open(mp3data->file, (char *)fname, FA_READ); /* 打开文件 */
    }
    if (res == 0 && mp3decoder != 0) /* 打开文件成功 */
    {
        f_lseek(mp3data->file, mp3ctrl->datastart); /* 跳过文件头中tag信息 */
        mp3_log("mp3ctrl->datastart:%d\r\n", mp3ctrl->datastart);
        MP3_SET_FREQ(mp3ctrl->samplerate); /* 设置播放频率 */
        mp3_set_state(1);
        buffer = mp3_malloc(MP3_FILE_BUF_SZ); /* 申请解码buf大小 */
        if (!buffer)
        {
            res = 1;
            mp3_log("mp3 malloc buffer err\r\n");
        }
        while (res == 0)
        {
            readptr = buffer; /* MP3读指针指向buffer */
            offset = 0;       /* 偏移量为0 */
            outofdata = 0;    /* 数据正常 */
            bytesleft = 0;
            res = f_read(mp3data->file, buffer, MP3_FILE_BUF_SZ, &br); /* 一次读取MP3_FILE_BUF_SZ字节 */
            mp3_log("f_read br:%d\r\n", br);
            if (res) /* 读数据出错了 */
            {
                res = 1;
                mp3_log("ERROR :mp3 read err\r\n");
                break;
            }

            if (br == 0) /* 读数为0,说明解码完成了 */
            {
                res = 1; /* 播放完成 */
                mp3_log("mp3 play end\r\n");
                break;
            }

            bytesleft += br; /* buffer里面有多少有效MP3数据? */
            err = 0;

            while (!outofdata) /* 没有出现数据异常(即可否找到帧同步字符) */
            {
                offset = MP3FindSyncWord(readptr, bytesleft); /* 在readptr位置,开始查找同步字符 */

                if (offset < 0) /* 没有找到同步字符,跳出帧解码循环 */
                {
                    outofdata = 1; /* 没找到帧同步字符 */
                }
                else /* 找到同步字符了 */
                {
                    readptr += offset;   /* MP3读指针偏移到同步字符处 */
                    bytesleft -= offset; /* buffer里面的有效数据个数,必须减去偏移量 */

                    if (mp3data->status & (1u << 5))
                        temp_buf = mp3data->buf2;
                    else
                        temp_buf = mp3data->buf1;

                    err = MP3Decode(mp3decoder, &readptr, &bytesleft, (short *)temp_buf, 0); /* 解码一帧MP3数据 */

                    if (err != 0)
                    {
                        mp3_log("decode error:%d\r\n", err);
                        break;
                    }
                    else
                    {
                        MP3GetLastFrameInfo(mp3decoder, &mp3frameinfo); /* 得到刚刚解码的MP3帧信息 */

                        if (mp3ctrl->bitrate != mp3frameinfo.bitrate) /* 更新码率 */
                            mp3ctrl->bitrate = mp3frameinfo.bitrate;

                        if (mp3data->status & (1u << 5))
                            temp_buf = mp3data->buf2;
                        else
                            temp_buf = mp3data->buf1;

                        mp3_fill_buffer((uint16_t *)temp_buf, mp3frameinfo.outputSamps, mp3frameinfo.nChans); /* 填充pcm数据 */
                    }

                    if (bytesleft < MAINBUF_SIZE * 2) /* 当数组内容小于2倍MAINBUF_SIZE的时候,必须补充新的数据进来 */
                    {
                        memmove(buffer, readptr, bytesleft);                                         /* 移动readptr所指向的数据到buffer里面,数据量大小为:bytesleft */
                        f_read(mp3data->file, buffer + bytesleft, MP3_FILE_BUF_SZ - bytesleft, &br); /* 补充余下的数据 */
                        if (br < MP3_FILE_BUF_SZ - bytesleft)
                        {
                            memset(buffer + bytesleft + br, 0, MP3_FILE_BUF_SZ - bytesleft - br);
                        }

                        bytesleft = MP3_FILE_BUF_SZ;
                        readptr = buffer;
                    }
                    while (mp3data->status & (0x01 << 0)) /* 正常播放中 */
                    {
                        mp3_delay_ms(MP3_DECODE_TIME);
                        mp3_get_curtime(mp3data->file, mp3ctrl);
                        if (mp3data->status & (0x01 << 1)) /* 暂停 */
                            break;                         /* 没有按下暂停 */
                    }

                    if ((mp3data->status & (0x01 << 0)) == 0) /* 请求结束播放/播放完成 */
                    {
                        res = 1;       /* 跳出上上级循环 */
                        outofdata = 1; /* 跳出上一级循环 */
                        break;
                    }
                }
            }
        }
        mp3_free(buffer);
        mp3_set_state(2);
    }
    else
        res = 0; /* 错误 */
    f_close(mp3data->file);
    MP3FreeDecoder(mp3decoder);
    mp3_free(mp3data->buf1);
    mp3_free(mp3data->buf2);
    mp3_free(mp3data->file);
    mp3_free(mp3ctrl);
    mp3_free(mp3data);
    
    mp3_locked = 0;                // 真正结束才解锁
    
    return res;
}

/**
 * @breif   设置音量
 * @param   volume:音量大小
 * @retval  无
 */
void mp3_play_set_volume(uint8_t volume)
{
    if (volume >= MP3_VOL_MAX)
        mp3_volume = MP3_VOL_MAX;
    mp3_volume = volume;
}

/**
 * @breif   设置播放状态
 * @param   state:播放状态
 * @note    1:开始播放 2:停止播放 3:恢复播放 4:暂停播放 5:音量加 6:音量减 7:快进 8:快退
 * @retval  无
 */
void mp3_set_state(uint8_t state)
{
    if (state == 1) // 开始播放
    {
        mp3data->status |= (0x01 << 0);
        mp3data->status |= (0x01 << 1);
        MP3_PLAY_START();
        mp3_log("mp3_play_start\r\n");
    }
    else if (state == 2) // 停止播放
    {
        mp3data->status &= ~(0x01 << 0);
        mp3data->status &= ~(0x01 << 1);
        MP3_PLAY_STOP();
        mp3_log("mp3_play_stop\r\n");
    }
    else if (state == 3) // 恢复播放
    {
        mp3data->status |= (0x01 << 1);
        MP3_PLAY_START();
        mp3_log("mp3_play_resume\r\n");
    }
    else if (state == 4) // 暂停播放
    {
        mp3data->status &= ~(0x01 << 1);
        MP3_PLAY_STOP();
        mp3_log("mp3_play_pause\r\n");
    }
    else if (state == 5) // 音量加
    {
        if (mp3_volume < MP3_VOL_MAX)
            mp3_volume++;
        mp3_log("mp3_volume:%d\r\n", mp3_volume);
    }
    else if (state == 6) // 音量减
    {
        if (mp3_volume > 0)
            mp3_volume--;
        mp3_log("mp3_volume:%d\r\n", mp3_volume);
    }
    else if (state == 7) // 快进
    {
        if (mp3_get_info_data(6) < mp3_get_info_data(3) - 5)
        {
            mp3data->status &= ~(0x01 << 1);
            HAL_Delay(100);
            memset(mp3data->buf1, 0, MP3_FILE_BUF_SZ * 2);
            memset(mp3data->buf2, 0, MP3_FILE_BUF_SZ * 2);
            mp3_file_seek(mp3data->file->fptr + 50 * 1024);
        }
        mp3_log("mp3_play_forward\r\n");
    }
    else if (state == 8) // 快退
    {
        if (mp3_get_info_data(6) > 5)
        {
            mp3data->status &= ~(0x01 << 1);
            HAL_Delay(100);
            memset(mp3data->buf1, 0, MP3_FILE_BUF_SZ * 2);
            memset(mp3data->buf2, 0, MP3_FILE_BUF_SZ * 2);
            mp3_file_seek(mp3data->file->fptr - 50 * 1024);
        }
        mp3_log("mp3_play_backward\r\n");
    }
}

MP3_PCM_DATA_TX_CALLBACK_FUN1
{
    mp3_dma_tx_callback();
}


MP3_PCM_DATA_TX_CALLBACK_FUN2
{
    mp3_dma_tx_callback();
}

/**
 * @breif   mp3获取歌曲信息
 * @param   index:歌曲信息索引
 * @note    1:歌曲名  2:歌手名 3:总时长 4:码率 5:采样率 6:当前播放时长 7:音量 8:播放状态{0:暂停 1:播放中} 9:播放状态{0:停止 1:播放}
 * @retval  无
 */
uint32_t mp3_get_info_data(uint8_t index)
{
    if (index == 1)
        return (uint32_t)mp3ctrl->title;
    else if (index == 2)
        return (uint32_t)mp3ctrl->artist;
    else if (index == 3)
        return mp3ctrl->totsec;
    else if (index == 4)
        return mp3ctrl->bitrate;
    else if (index == 5)
        return mp3ctrl->samplerate;
    else if (index == 6)
        return mp3ctrl->cursec;
    else if (index == 7)
        return mp3_volume;
    else if (index == 8)
    {
        if (mp3data->status & (0x01 << 1))
            return 1;
        else
            return 0;
    }
    else if (index == 9)
    {
        if (mp3data->status & (0x01 << 0))
            return 1;
        else
            return 0;
    }
    return 0;
}
