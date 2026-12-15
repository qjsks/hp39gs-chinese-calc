/* HP 39gs 中文计算器 aplet: 时钟 / 进制转换 / 二次方程 */
#include <stdint.h>
#include <hpmath.h>
#include <hpconio.h>
#include <hptime.h>
#include "hp39kbd.h"
#include "key_event.h"
#include "user_main.h"
#include "zh.h"

extern uint8_t *__display_buf;

#define MAGIC ((unsigned *)0x0003FFF0)

/* GB2312 字库在固件中的地址表（来自 Explorer display.c，对应 hp39gs_v2.22_update.bin） */
static const unsigned int foff[][2] = {
    {0x7FD10, 0}, {0xBF640, 110}, {0xE2920, 94*4}, {0xE2BD0, 94*5},
    {0xE2C90, 502}, {0xE2D50, 94*6}, {0xE2E60, 94*7}, {0xDEEA0, 612},
    {0xBFE50, 694}, {0x3ABF0, 94*15}, {0xF6F80, 94*15 + 0x5400/8}
};

static void draw_cp(unsigned int cp, int x, int y) {
    const unsigned char *ptr = 0;
    int i;
    for (i = (int)(sizeof(foff)/sizeof(foff[0])) - 1; i >= 0; i--) {
        if (cp >= foff[i][1]) {
            cp -= foff[i][1];
            ptr = (const unsigned char *)(foff[i][0] + cp * 8);
            break;
        }
    }
    if (!ptr) return;
    {
        int pos = 7, row, col;
        for (row = 0; row < 8; row++, y++) {
            for (col = 0; col < 8; col++, x++) {
                if ((*ptr >> pos) & 1) {
                    if (x >= 0 && x < 131 && y >= 0 && y < 64)
                        __display_buf[y * 20 + (x >> 3)] |= (uint8_t)(1 << (x & 7));
                }
                if (pos) pos--; else { pos = 7; ptr++; }
            }
            x -= 8;
        }
    }
}

/* 支持 ASCII（1 字节）和 GB2312（2 字节）混排 */
static void draw_text(int x, int y, const unsigned char *s) {
    while (*s) {
        if (*s < 0x80) {
            if (*s >= 0x21) draw_cp(2 * 94 + (*s - 0x21), x, y);
            s++;
            x += 5;
        } else if (s[1]) {
            unsigned page = (unsigned)(s[0] - 0xA0), id = (unsigned)(s[1] - 0xA0);
            if (page >= 1 && page <= 87) draw_cp((page - 1) * 94 + (id - 1), x, y);
            s += 2;
            x += 9;
        } else break;
    }
}

static void draw_num(int x, int y, long v) {
    char b[24];
    int n = 0, i, m = 0;
    char t[24];
    unsigned long uv;
    if (v < 0) { b[n++] = '-'; uv = (unsigned long)(-v); } else uv = (unsigned long)v;
    if (!uv) t[m++] = '0';
    while (uv) { t[m++] = (char)('0' + uv % 10); uv /= 10; }
    for (i = m - 1; i >= 0; i--) b[n++] = t[i];
    b[n] = 0;
    draw_text(x, y, (const unsigned char *)b);
}

static void draw_fnum(int x, int y, double v) {
    char b[28];
    int n = 0, m = 0, i;
    char t[20];
    long ip, fp;
    if (v < 0) { b[n++] = '-'; v = -v; }
    ip = (long)v;
    fp = (long)((v - (double)ip) * 100.0 + 0.5);
    if (fp >= 100) { ip++; fp -= 100; }
    if (!ip) t[m++] = '0';
    while (ip) { t[m++] = (char)('0' + ip % 10); ip /= 10; }
    for (i = m - 1; i >= 0; i--) b[n++] = t[i];
    b[n++] = '.';
    b[n++] = (char)('0' + fp / 10);
    b[n++] = (char)('0' + fp % 10);
    b[n] = 0;
    draw_text(x, y, (const unsigned char *)b);
}

static void draw_bin_str(int x, int y, unsigned long v) {
    char b[40];
    int n = 0, i;
    if (!v) { draw_text(x, y, (const unsigned char *)"0"); return; }
    while (v) { b[n++] = (char)('0' + (v & 1)); v >>= 1; }
    for (i = 0; i < n; i++) draw_cp(2 * 94 + (b[n - 1 - i] - 0x21), x + i * 5, y);
}

static void draw_base_str(int x, int y, unsigned long v, unsigned base) {
    static const char dig[] = "0123456789ABCDEF";
    char b[40];
    int n = 0, i;
    if (!v) { draw_text(x, y, (const unsigned char *)"0"); return; }
    while (v) { b[n++] = dig[v % base]; v /= base; }
    for (i = 0; i < n; i++) draw_cp(2 * 94 + (b[n - 1 - i] - 0x21), x + i * 5, y);
}

static int key_poll(void) {
    if (!any_key_pressed) return KEY_EVENT_NULL;
    return get_key();
}

static int event_handler(unsigned col, unsigned row) {
    if ((col == 7 && row == 0) || (col == 4 && row == 6) || (col == 6 && row == 6))
        return KEY_EVENT_HOME;
    if (col == 7 && row == 1) { while (any_key_pressed); return KEY_EVENT_VIEWS; }
    if (row == 6 && col == 0) { while (any_key_pressed); return KEY_EVENT_ENTER; }
    delay(625000);
    if (col == 6 && row < 4) return KEY_D_PAD + row;
    if ((col >= 1 && col <= 3) && (row >= 3 && row <= 5)) return (6 - row) * 3 - col + 1;
    if ((col >= 1 && col <= 3) && row == 6) return 0;   /* 数字键 0 */
    return KEY_EVENT_NULL;
}

static void clock_view(void) {
    for (;;) {
        struct tm t;
        sys_tm_RTC(&t);
        _clear_screen();
        draw_text(44, 2, T_CLOCK);
        {
            char b[10];
            b[0] = (char)('0' + t.tm_hour / 10); b[1] = (char)('0' + t.tm_hour % 10); b[2] = ':';
            b[3] = (char)('0' + t.tm_min / 10);  b[4] = (char)('0' + t.tm_min % 10);  b[5] = ':';
            b[6] = (char)('0' + t.tm_sec / 10);  b[7] = (char)('0' + t.tm_sec % 10);  b[8] = 0;
            draw_text(26, 18, (const unsigned char *)b);
        }
        draw_text(44, 32, T_DATE);
        {
            char b[12];
            int y = t.tm_year + 1900, m = t.tm_mon + 1, d = t.tm_mday;
            b[0] = (char)('0' + y / 1000); b[1] = (char)('0' + (y / 100) % 10);
            b[2] = (char)('0' + (y / 10) % 10); b[3] = (char)('0' + y % 10);
            b[4] = '-'; b[5] = (char)('0' + m / 10); b[6] = (char)('0' + m % 10);
            b[7] = '-'; b[8] = (char)('0' + d / 10); b[9] = (char)('0' + d % 10);
            b[10] = 0;
            draw_text(26, 46, (const unsigned char *)b);
        }
        {
            int k = key_poll();
            if (k == KEY_EVENT_HOME || k == KEY_EVENT_VIEWS) return;
        }
        delay(6250000);
    }
}

static long input_num(const unsigned char *title) {
    long v = 0;
    for (;;) {
        _clear_screen();
        draw_text(10, 2, title);
        draw_text(8, 22, (const unsigned char *)"N=");
        draw_num(28, 22, v);
        draw_text(20, 46, T_ENTER_HINT);
        {
            int k = get_key();
            if (k == KEY_EVENT_HOME) return -1;
            if (k == KEY_EVENT_ENTER) return v;
            if (k >= 0 && k <= 9) { if (v <= 25) v = v * 10 + k; }
        }
    }
}

static void base_view(void) {
    long v;
    _clear_screen();
    v = input_num(T_INPUT);
    if (v < 0) return;
    _clear_screen();
    draw_text(4, 2, T_BIN);
    draw_bin_str(50, 2, (unsigned long)v);
    draw_text(4, 16, T_OCT);
    draw_base_str(50, 16, (unsigned long)v, 8);
    draw_text(4, 30, T_HEX);
    draw_base_str(50, 30, (unsigned long)v, 16);
    draw_text(30, 48, T_BACK);
    get_key();
}

static void quad_view(void) {
    long a, b, c;
    _clear_screen();
    draw_text(20, 2, T_QA);
    a = input_num(T_QA);
    if (a < 0) return;
    draw_text(20, 2, T_QB);
    b = input_num(T_QB);
    if (b < 0) return;
    draw_text(20, 2, T_QC);
    c = input_num(T_QC);
    if (c < 0) return;
    _clear_screen();
    draw_text(4, 2, T_QD);
    {
        double d = (double)b * (double)b - 4.0 * (double)a * (double)c;
        draw_fnum(56, 2, d);
        if (d >= 0.0) {
            double s = sqrt(d);
            draw_text(4, 16, T_QX1);
            draw_fnum(30, 16, (-(double)b + s) / (2.0 * (double)a));
            draw_text(4, 30, T_QX2);
            draw_fnum(30, 30, (-(double)b - s) / (2.0 * (double)a));
        } else {
            draw_text(30, 26, T_QNO);
        }
    }
    draw_text(30, 48, T_BACK);
    get_key();
}

static void show_menu(void) {
    _clear_screen();
    draw_text(30, 2, T_TITLE);
    draw_text(10, 16, T_M1);
    draw_text(10, 26, T_M2);
    draw_text(10, 36, T_M3);
    draw_text(34, 52, T_HINT);
}

int user_init(void *init) {
    (void)init;
    if (*MAGIC != 0xC0DEBA5E) {
        _clear_screen();
        draw_text(20, 26, T_ERR);
        get_key();
        return 0;
    }
    for (;;) {
        show_menu();
        {
            int k = get_key();
            if (k == KEY_EVENT_HOME) return 0;
            if (k == 1) clock_view();
            else if (k == 2) base_view();
            else if (k == 3) quad_view();
        }
    }
}
