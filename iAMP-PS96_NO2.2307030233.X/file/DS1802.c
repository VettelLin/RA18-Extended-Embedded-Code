#include "DS1802.h"
#include "ABIS_User.h"
#include <stdint.h>
#include <stdbool.h>

/* -------------------------------------------------------
 * 外部延时函数（项目里已有实现）
 * ----------------------------------------------------- */
extern void Delay_ms(unsigned int ms);

/* -------------------------------------------------------
 * 环境温度缓存：单位 0.01℃
 * 由 Ambient_UpdateOnce() 更新，供 0x05 状态包使用
 * ----------------------------------------------------- */
volatile uint16_t g_ambient_x100 = 0;

/* -------------------------------------------------------
 * 微秒级延时（保留你现有实现或本实现均可）
 * ----------------------------------------------------- */
inline void DelayUs(unsigned int Tmr)
{
    unsigned char i;
    for (i = 0; i < 2; i++) { asm("nop"); asm("nop"); asm("nop"); }
    if (Tmr > 1) {
        Tmr -= 1;
        for (; Tmr > 0; Tmr--) {
            for (i = 0; i < 3; i++) { asm("nop"); asm("nop"); asm("nop"); }
            asm("nop");
        }
    }
}

/* -------------------------------------------------------
 * One-Wire 基本原语
 * ----------------------------------------------------- */
static void OW_WriteBit(uint8_t b)
{
    if (b) {
        DQ_PULLLOW();  DelayUs(6);
        DQ_RELEASE();  DelayUs(64);
    } else {
        DQ_PULLLOW();  DelayUs(60);
        DQ_RELEASE();  DelayUs(10);
    }
}

static uint8_t OW_ReadBit(void)
{
    uint8_t r;
    DQ_PULLLOW();  DelayUs(6);
    DQ_RELEASE();  DelayUs(9);
    r = DQ_READ();
    DelayUs(55);
    return r;
}

static void OW_WriteByte(uint8_t v)
{
    int i;
    for (i = 0; i < 8; i++) {
        OW_WriteBit((uint8_t)(v & 0x01u));
        v >>= 1;
    }
}

static uint8_t OW_ReadByte(void)
{
    int i;
    uint8_t v = 0;
    for (i = 0; i < 8; i++) {
        v >>= 1;
        if (OW_ReadBit()) v |= 0x80u;
    }
    return v;
}

static uint8_t crc8_maxim(const uint8_t *p, int n)
{
    uint8_t crc = 0;
    int i, b;
    for (i = 0; i < n; i++) {
        uint8_t in = p[i];
        for (b = 0; b < 8; b++) {
            uint8_t mix = (uint8_t)((crc ^ in) & 1u);
            crc >>= 1;
            if (mix) crc ^= 0x8Cu;
            in >>= 1;
        }
    }
    return crc;
}

static bool OW_Reset(void)
{
    bool presence;
    DQ_RELEASE();  DelayUs(3);
    DQ_PULLLOW();  DelayUs(480);
    DQ_RELEASE();  DelayUs(70);
    presence = (DQ_READ() == 0);   /* 0 = 有器件响应 */
    DelayUs(410);
    return presence;
}

/* -------------------------------------------------------
 * 对外 API
 * ----------------------------------------------------- */
void Ds18Init(void)
{
#if defined(DQ_ANSEL)
    DQ_ANSEL = 0;      /* 数字功能 */
#endif
#if defined(DQ_ODC)
    DQ_ODC   = 1;      /* 开漏 */
#endif
    DQ_RELEASE();      /* 空闲高，由外部上拉 */
}

float DS18GetTemp(void)
{
    uint8_t scratch[9];
    int16_t raw;
    float c;
    int i;

    if (!OW_Reset()) {
        return 85.0f;  /* 无器件或总线问题，上层可过滤 */
    }
    OW_WriteByte(0xCC);  /* SKIP ROM */
    OW_WriteByte(0x44);  /* CONVERT T */
    Delay_ms(750);       /* 三线供电可直接等待；寄生电源需强上拉 */

    if (!OW_Reset()) {
        return 85.0f;
    }
    OW_WriteByte(0xCC);
    OW_WriteByte(0xBE);  /* READ SCRATCHPAD */

    for (i = 0; i < 9; i++) {
        scratch[i] = OW_ReadByte();
    }
    if (crc8_maxim(scratch, 9) != 0) {
        return 85.0f;     /* CRC 错误 */
    }

    raw = (int16_t)((((int16_t)scratch[1]) << 8) | scratch[0]);
    c = (float)raw / 16.0f;   /* 12-bit 精度，0.0625℃/LSB */
    return c;
}

/* -------------------------------------------------------
 * 每 ~1s 调用一次：读取 DS18B20，更新 g_ambient_x100
 * 在主循环里通过 g_flag_update_ambient 触发
 * ----------------------------------------------------- */
void Ambient_UpdateOnce(void)
{
    float c = DS18GetTemp();  /* 内部含 ~750ms 等待，避免在中断里调用 */
    /* 过滤上电默认 85.0℃ 与明显异常 */
    if (c > -20.0f && c < 120.0f && (c < 84.5f || c > 85.5f)) {
        uint16_t v = (uint16_t)(c * 100.0f + 0.5f);  /* 四舍五入到 0.01℃ */
        g_ambient_x100 = v;
    }
    /* 否则保持上次有效值 */
}
