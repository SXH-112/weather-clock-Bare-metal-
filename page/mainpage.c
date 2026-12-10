#include "st7789.h"
#include "image.h"
#include "page.h"
#include <stdio.h>
#include <string.h>
#include "app.h"
#include "rtc.h"
#include <time.h>
#include "W25Q64.h" 

static const unsigned char Image_wifi1[] = { 0XB9,0X5C,0XD9,0X5C,0XBA,0X5C,0XBA,0X5C,0XF6,0XEC,0XF7,0XCC,0XBA,0X5C,0XDA,0X54,
0XD9,0X5C,0XBA,0X5C,0XBA,0X5C,0XB9,0X5C,0XBA,0X5C,0XD9,0X6C,0XF7,0XE4,0XF7,0XDC,
0XBA,0X5C,0XBA,0X5C,0XB9,0X5C,0XB9,0X5C,0XD9,0X5C,0XBA,0X5C,0XB9,0X5C,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD8,0X8C,0XF7,0XB4,0XF7,0XC4,0XD7,0XC4,0XD8,0XAC,
0XD8,0XAC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF7,0XDC,0XB9,0X5C,0XD9,0X5C,0XD9,0X5C,
0XB9,0X5C,0XBA,0X5C,0XBA,0X5C,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XBA,0X5C,0XB9,0X5C,0XD9,0X5C,0XB9,0X5C,0XB9,0X5C,0XF7,0XCC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD8,0XAC,0XD9,0X5C,0XBA,0X5C,
0XD9,0X64,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD8,0XAC,0XB9,0X64,
0XDA,0X54,0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XD9,0X64,0XD8,0XB4,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XB9,0X5C,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XD9,0X74,0XBA,0X5C,0XD9,0X84,0XF7,0XDC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XF7,0XCC,0XD9,0X6C,0XD9,0X5C,0XD8,0XA4,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD8,0XB4,
0XD8,0X94,0XF6,0XFC,0XD8,0XB4,0XDA,0X5C,0XD8,0X94,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD9,0X84,
0XB9,0X5C,0XF7,0XDC,0XF6,0XFC,0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XF4,0XF7,0XDC,0XF7,0XDC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF7,0XDC,0XBA,0X5C,0XBA,0X5C,0XB9,0X5C,
0XD9,0X5C,0XBA,0X5C,0XB9,0X6C,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD9,0X84,0XB9,0X5C,
0XBA,0X5C,0XD9,0X5C,0XB9,0X5C,0XD9,0X5C,0XBA,0X5C,0XD8,0XAC,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XD9,0X5C,0XBA,0X5C,0XB9,0X5C,0XB9,0X5C,0XBA,0X5C,0XBA,0X5C,0XF7,0XCC,
0XF7,0XD4,0XBA,0X5C,0XD9,0X7C,0XF6,0XF4,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XF7,0XEC,0XBA,0X5C,0XB9,0X5C,0XF6,0XEC,0XD7,0XAC,0XB9,0X5C,0XBA,0X5C,0XD9,0X5C,
0XB9,0X5C,0XBA,0X5C,0XBA,0X5C,0XB9,0X5C,0XBA,0X5C,0XD8,0XAC,0XF6,0XFC,0XF6,0XFC,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XD9,0X7C,0XD9,0X5C,
0XB9,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,
0XBA,0X5C,0XF7,0XDC,0XF6,0XFC,0XF6,0XFC,0XF7,0XCC,0XD9,0X84,0XD8,0X94,0XF6,0XE4,
0XF6,0XFC,0XF6,0XFC,0XD8,0X9C,0XB9,0X5C,0XBA,0X5C,0XD9,0X5C,0XB9,0X5C,0XBA,0X5C,
0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XD8,0X94,0XB9,0X5C,
0XB9,0X5C,0XBA,0X5C,0XBA,0X5C,0XD9,0X5C,0XB9,0X5C,0XB8,0X84,0XB9,0X5C,0XBA,0X5C,
0XB9,0X5C,0XB9,0X5C,0XBA,0X5C,0XB9,0X5C,0XB9,0X5C,0XBA,0X5C,0XD9,0X5C,0XBA,0X5C,
0XD9,0X5C,0XD9,0X5C,0XB9,0X5C,0XBA,0X5C,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,
0XB9,0X5C,0XB9,0X5C,0XB9,0X5C,0XD9,0X5C,0XB9,0X5C,0XBA,0X5C,0XBA,0X5C,0XB9,0X54,
0XB9,0X5C,0XB9,0X5C,0XB9,0X54,0XBA,0X5C,0XB9,0X5C,0XB9,0X5C,0XBA,0X5C,0XB9,0X5C,
0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XF6,0XFC,0XB9,0X5C,0XD9,0X5C,0XB9,0X5C,0XBA,0X5C,
0XBA,0X5C,0XD9,0X5C,0XB9,0X5C,0XBA,0X5C,0XD9,0X5C,0XB9,0X5C,0XBA,0X5C,0XB9,0X5C,
0XBA,0X5C,0XB9,0X5C,0XD9,0X5C,0XD9,0X5C,0XB9,0X7C,0XF6,0XF4,0XF6,0XF4,0XB9,0X5C,
0XBA,0X5C,0XBA,0X5C,0XB9,0X5C,0XD9,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XB9,0X5C,
0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,
0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,
0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,0XBA,0X5C,};

static const unsigned char Image_tem[] = { 0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0XE0,0XCC,0XCC,0XD5,0X10,0XDE,
0X46,0XD5,0XE2,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0XE1,0XCC,0X5D,0XE7,0X3E,0XDF,0X1C,0XDF,0X7F,0XE7,
0X52,0XDE,0XE1,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0XE2,0XCC,0X74,0XDE,0XFC,0XDE,0X5D,0XEF,0XDF,0XFF,0X1C,0XE7,0X5E,0XE7,
0X89,0XD5,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0XE0,0XCC,0X3D,0XE7,0XFB,0XDE,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0XBA,0XD6,0X96,0XDE,
0XE2,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X03,0XCD,
0X1E,0XDF,0X3C,0XE7,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0XDB,0XDE,0XDA,0XDE,0XE1,0XCC,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X23,0XCD,0X1E,0XDF,
0X1C,0XE7,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0XBA,0XD6,0XFB,0XDE,0XE0,0XCC,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XD5,0X1E,0XDF,0X3B,0XE7,
0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0XBA,0XD6,0XDB,0XDE,0XE1,0XCC,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X23,0XCD,0XFE,0XD6,0X1B,0XE7,0XFF,0XFF,
0XFF,0XFF,0XFF,0XFF,0X99,0XD6,0XDB,0XDE,0XE1,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X23,0XCD,0XFE,0XD6,0XFC,0XDE,0XFF,0XFF,0XFF,0XFF,
0XFF,0XFF,0X99,0XD6,0XBB,0XD6,0XE1,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XD5,0XDD,0XD6,0XFB,0XDE,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,
0X79,0XCE,0XBA,0XD6,0XE0,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XD5,0XBD,0XD6,0XFB,0XDE,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0X59,0XCE,
0XBA,0XD6,0XE1,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XD5,0XBD,0XCE,0XDB,0XDE,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0X59,0XCE,0X9A,0XD6,
0XE1,0XCC,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XD5,
0X9D,0XCE,0XDB,0XDE,0XFF,0XFF,0XFF,0XFF,0XFF,0XFF,0X59,0XCE,0X9A,0XD6,0X01,0XCD,
0X24,0XCD,0X45,0XD5,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XD5,0X9C,0XCE,
0XDB,0XDE,0XFF,0XFF,0XBA,0XD6,0XDB,0XDE,0X59,0XCE,0X79,0XCE,0XE1,0XCC,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XD5,0X7C,0XC6,0XBA,0XD6,
0XFF,0XFF,0X59,0XCE,0X79,0XCE,0X38,0XCE,0X79,0XCE,0XE1,0XCC,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XD5,0X5C,0XC6,0XBA,0XD6,0XFF,0XFF,
0XFF,0XFF,0XFF,0XFF,0X18,0XC6,0X79,0XCE,0X01,0XCD,0X24,0XCD,0X44,0XD5,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X5C,0XC6,0XBA,0XD6,0XFF,0XFF,0XFF,0XFF,
0XFF,0XFF,0X18,0XC6,0X59,0XCE,0X01,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XD5,0X3B,0XC6,0X9A,0XD6,0XFF,0XFF,0X17,0XBE,0X38,0XC6,
0X18,0XC6,0X39,0XC6,0X01,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X44,0XD5,0X1B,0XC6,0X9A,0XD6,0XFF,0XFF,0X9A,0XD6,0XBA,0XD6,0XF8,0XC5,
0X38,0XCE,0X01,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X44,0XD5,0X3B,0XBE,0X79,0XCE,0XFF,0XFF,0X7E,0XDF,0XFF,0XFF,0XD7,0XBD,0X38,0XC6,
0X01,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X1A,0XBE,0X99,0XD6,0X7E,0XDF,0X9C,0X9E,0XFF,0XFF,0XD7,0XBD,0X38,0XC6,0X01,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X44,0XD5,0XFA,0XB5,
0X99,0XD6,0X5E,0XD7,0XB6,0XBD,0XB6,0XB5,0XD7,0XBD,0X18,0XC6,0X01,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X44,0XD5,0XFA,0XB5,0X79,0XD6,
0X5E,0XD7,0XF8,0XAD,0XDB,0XDE,0XD7,0XBD,0X18,0XC6,0X01,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X44,0XD5,0XDA,0XB5,0X79,0XD6,0X5E,0XD7,
0X3C,0X96,0XDF,0XF7,0X96,0XB5,0XF7,0XBD,0X01,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X44,0XD5,0XD9,0XB5,0X79,0XD6,0X5E,0XCF,0X1B,0X8E,
0XDF,0XF7,0X96,0XB5,0XF7,0XBD,0X01,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X43,0XD5,0XB9,0XAD,0X59,0XCE,0X3E,0XC7,0XFB,0X85,0XFF,0XF7,
0X96,0XB5,0XF8,0XBD,0X00,0XD5,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X23,0XCD,
0X67,0XD5,0XD9,0XB5,0X95,0XB5,0X17,0XC6,0X3E,0XC7,0XDB,0X7D,0XDF,0XF7,0X14,0XA5,
0X96,0XB5,0XB7,0XB5,0X42,0XD5,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X44,0XD5,0XBA,0XAD,
0X55,0XAD,0XD7,0XBD,0XDF,0XFF,0XFD,0XC6,0XBA,0X75,0XDF,0XEF,0X7D,0XEF,0X35,0XAD,
0X76,0XB5,0XB9,0XB5,0X21,0XD5,0X24,0XCD,0X01,0XD5,0X97,0XB5,0X55,0XAD,0X59,0XCE,
0XFF,0XFF,0X1C,0XC7,0XBA,0X75,0XDB,0X7D,0XD9,0X75,0X7E,0XE7,0XFF,0XFF,0X55,0XAD,
0X76,0XAD,0XB0,0XC5,0X23,0XCD,0X69,0XCD,0X77,0XA5,0X55,0XAD,0XFF,0XFF,0X1B,0X96,
0X3B,0X8E,0X7F,0XE7,0X9F,0XE7,0X5F,0XDF,0X9A,0X75,0X3D,0XCF,0XDF,0XFF,0XF3,0X9C,
0X99,0XAD,0X43,0XD5,0X71,0XBD,0X14,0XA5,0X3C,0XE7,0X7E,0XE7,0XD9,0X4C,0X5E,0XCF,
0XBD,0XBE,0XBD,0XB6,0XBC,0XB6,0X1E,0XC7,0X98,0X44,0XFF,0XFF,0XF7,0XC5,0X56,0XAD,
0X6A,0XCD,0X75,0XB5,0XD3,0X9C,0XDE,0XFF,0X1B,0X96,0XF9,0X54,0X3A,0X65,0X3C,0X8E,
0X3C,0X96,0X1B,0X8E,0XF9,0X5C,0XB9,0X4C,0X5E,0XD7,0X1B,0XE7,0X15,0XA5,0X2C,0XBD,
0X97,0XAD,0XD3,0X9C,0XFF,0XFF,0X9A,0X85,0XB9,0X4C,0XB9,0X4C,0X99,0X4C,0X99,0X44,
0X99,0X44,0XD9,0X54,0X78,0X44,0XFD,0XCE,0X3C,0XE7,0XF4,0X9C,0X2B,0XBD,0X52,0XAD,
0XD3,0X9C,0XBE,0XF7,0XBC,0XBE,0X38,0X34,0X98,0X44,0X59,0X44,0X58,0X44,0X78,0X44,
0X78,0X44,0XB7,0X1B,0XBF,0XEF,0X9A,0XD6,0X15,0X9D,0X4C,0XBD,0X6E,0XC5,0XF4,0X9C,
0X18,0XC6,0XFF,0XFF,0X75,0X1B,0X18,0X34,0X18,0X2C,0X18,0X34,0X18,0X34,0XF7,0X23,
0X19,0X65,0XFF,0XFF,0XF3,0X9C,0X16,0X9D,0X47,0XD5,0X43,0XD5,0X18,0X9D,0X92,0X94,
0XBE,0XF7,0XFF,0XFF,0XD6,0X2B,0XF5,0X02,0X36,0X03,0XD5,0X02,0XD9,0X64,0XFF,0XFF,
0XBA,0XD6,0XD3,0X9C,0X55,0XA5,0X21,0XD5,0X23,0XCD,0X6D,0XBD,0XF5,0X9C,0X72,0X94,
0X7D,0XEF,0XFF,0XFF,0X7E,0XE7,0XFD,0XCE,0XBF,0XF7,0XFF,0XFF,0XDB,0XDE,0X92,0X94,
0XF7,0X94,0X66,0XD5,0X24,0XCD,0X24,0XCD,0X41,0XD5,0X31,0XAD,0XF5,0X94,0X92,0X94,
0X75,0XAD,0XFB,0XDE,0X3C,0XE7,0XBA,0XD6,0XF3,0X9C,0XB2,0X94,0XF7,0X94,0X4A,0XC5,
0X23,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X21,0XD5,0X6D,0XC5,0XF7,0X94,0XB4,0X94,
0X92,0X94,0X92,0X8C,0XB2,0X94,0XD5,0X94,0X16,0X9D,0X47,0XCD,0X23,0XD5,0X24,0XCD,
0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X23,0XCD,0X42,0XD5,0X6B,0XC5,0X2F,0XB5,
0XEE,0XAC,0X4F,0XB5,0X69,0XCD,0X42,0XD5,0X24,0XCD,0X24,0XCD,0X24,0XCD,0X24,0XCD,
};


const image_t image_wifi1 =
{
    .width = 20,
    .height =17 ,
    .data = Image_wifi1,
};

const image_t image_tem =
{
    .width = 15,
    .height =40 ,
    .data = Image_tem,
};

 struct tm Timedata={0};





void mainPage_display_1(void)
{
	const uint16_t color_bg=mkcolor(255,255,255);//背景色白色
	st7789_fill_color(0,0,ST7789_WIDTH-1,ST7789_HEIGHT-1,color_bg);
	do
	{
	st7789_fill_color(15,15,15+210-1,15+130-1,mkcolor(88,151,207));
		st7789_draw_image(19,20,&image_wifi1);//后续需要完善一下wifi信号根据不同强度格子变化
		main_page_redraw_wifi_ssid(WIFI_SSID);
//		const char *ssid = WIFI_SSID;
//		int ssid_len = strlen(ssid) * font_16.size / 2;
//        uint16_t ssid_x = 50;
//        if (ssid_len < 165)
//            ssid_x = 215 - ssid_len;
//		st7789_write_string(ssid_x, 18, ssid, mkcolor(250,150,180), mkcolor(88,151,207), &font_16);
		
//	st7789_write_string(173, 18, "suuuu", mkcolor(250,150,180), mkcolor(88,151,207), &font_16);
		main_page_redraw_time(&Timedata);
//	st7789_write_string(75, 60, "--:--", mkcolor(250,150,180), mkcolor(88,151,207), &font_32);
		main_page_redraw_data(&Timedata);
//	st7789_write_string(56, 108, "2026/11/14", mkcolor(250,150,180), mkcolor(88,151,207), &font_16);
		main_page_redraw_weekday(&Timedata);
//	st7789_write_string(150, 108, "sun", mkcolor(250,150,180), mkcolor(88,151,207), &font_16);
		                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      
	} while(0);//实现代码区域类似一个region 代码块 然后老师的代码还要实现读wifi进去自动实现右对齐等 我暂时没写 写在后面注释上了 回头完善的时候加上
	
	/*  do {
        const uint16_t color_bg = mkcolor(248, 248, 248);
        st7789_fill_color(15, 15, 224, 154, color_bg);
        st7789_draw_image(23, 20, &icon_wifi);
        const char *ssid = WIFI_SSID;
        int ssid_len = strlen(ssid) * font16_maple.size / 2;
        uint16_t ssid_x = 50;
        if (ssid_len < 165)
            ssid_x = 215 - ssid_len;
        st7789_write_string(ssid_x, 23, ssid, mkcolor(143, 143, 143), color_bg, &font16_maple);
    } while (0);*/
	
	do{
		st7789_fill_color(15,160,15+100-1,160+145-1,mkcolor(102,159,55));
		st7789_write_string(19, 165, "INNER", mkcolor(250,150,180), mkcolor(102,159,55), &font_16);
		st7789_write_string(19, 189, "TEM", mkcolor(250,150,180), mkcolor(102,159,55), &font_16);
		main_page_redraw_inner_temprature(999.9f);
		st7789_write_string(88, 213, "C", mkcolor(250,150,180), mkcolor(102,159,55), &font_32);
		st7789_write_string(77, 205, "0", mkcolor(250,150,180), mkcolor(102,159,55), &font_16);
		st7789_write_string(19, 244, "HUM", mkcolor(250,150,180), mkcolor(102,159,55), &font_16);
		st7789_write_string(88, 264, "%", mkcolor(250,150,180), mkcolor(102,159,55), &font_32);
		main_page_redraw_inner_humidity(999.9f);
	}while(0);
	
	do{
	st7789_fill_color(125,160,125+100-1,160+145-1,mkcolor(205,166,37));
	main_page_redraw_outdoor_city("DongGuan");
//	st7789_write_string(128, 165, "DongGuan", mkcolor(250,150,180), mkcolor(205,166,37), &font_16); 
	main_page_redraw_outdoor_temprature(999.9f);
	st7789_write_string(198, 213, "C", mkcolor(250,150,180), mkcolor(205,166,37), &font_16);
	st7789_write_string(188, 193, "0", mkcolor(250,150,180), mkcolor(205,166,37), &font_16);
	main_page_redraw_outdoor_weather(0);
	st7789_draw_image(138,254,&image_tem);//内存不够了，天气的图标就没做，先换成文字吧
	}while(0);
	
	
//	st7789_write_string(75, 63, "\xB1\xFD\xB1\xFD\xB5\xC4", mkcolor(249,6,2), color_bg, &font_32);
//	st7789_write_string(61, 111, "\xCC\xEC\xC6\xF8\xCA\xB1\xD6\xD3", mkcolor(93,181,60), color_bg, &font_32);
//	st7789_write_string(64, 149, "loading", mkcolor(0,0,0), color_bg, &font_32);
	
}

void mainPage_display(void)
{
	st7789_draw_image_from_W25Q64(0,0,240,320,0x0C0000);
	
	do
	{
		
		//后续需要完善一下wifi信号根据不同强度格子变化
		main_page_redraw_wifi_ssid(WIFI_SSID);
		main_page_redraw_time(&Timedata);
		main_page_redraw_data(&Timedata);
		main_page_redraw_weekday(&Timedata);
		                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      
	} while(0);//实现代码区域类似一个region 代码块 然后老师的代码还要实现读wifi进去自动实现右对齐等 我暂时没写 写在后面注释上了 回头完善的时候加上
	
	
	
	do{
		
		st7789_write_string(19, 165, "INNER", mkcolor(255,255,255), mkcolor(102,159,55), &font_16);
		st7789_write_string(19, 189, "TEM", mkcolor(255,255,255), mkcolor(102,159,55), &font_16);
		main_page_redraw_inner_temprature(999.9f);
		st7789_write_string(88, 213, "C", mkcolor(255,255,255), mkcolor(102,159,55), &font_32);
		st7789_write_string(77, 205, "0", mkcolor(255,255,255), mkcolor(102,159,55), &font_16);
		st7789_write_string(19, 244, "HUM", mkcolor(255,255,255), mkcolor(102,159,55), &font_16);
		st7789_write_string(88, 264, "%", mkcolor(255,255,255), mkcolor(102,159,55), &font_32);
		main_page_redraw_inner_humidity(999.9f);
	}while(0);
	
	do{
	
	main_page_redraw_outdoor_city("DongGuan");
	main_page_redraw_outdoor_temprature(999.9f);
	st7789_write_string(198, 213, "C", mkcolor(255,255,255), mkcolor(205,166,37), &font_32);
	st7789_write_string(188, 205, "0", mkcolor(255,255,255), mkcolor(205,166,37), &font_16);
	main_page_redraw_outdoor_weather(0);
//	st7789_draw_image(138,254,&image_tem);//内存不够了，天气的图标就没做，先换成文字吧
	}while(0);
	
}

void main_page_redraw_wifi_ssid(const char*ssid)//想局部改动这样整体不闪了
{
	char str[21];
	snprintf(str,21,"%20s",ssid);//右对齐，前面的用空格填充了，这样避免了更换ssid之后给你之前的名字在一起导致乱码，下面计算长度的可以注释掉了，利用标准库简化了代码
//	 int ssid_len = strlen(ssid) * font16_maple.size / 2;
//        uint16_t ssid_x = 50;
//        if (ssid_len < 165)
//            ssid_x = 215 - ssid_len;
	st7789_write_string(173, 18, ssid, mkcolor(255,255,255), mkcolor(88,151,207), &font_16);
}

void main_page_redraw_inner_temprature(const float tem)
{
	char str[10]={'-','-'};
	if(tem>-10.0f&&tem<=100.0f)
	{
		snprintf(str,sizeof(str),"%2.0f",tem);//最大允许输出两个字节
	}
	st7789_write_string(37, 213, str, mkcolor(255,255,255), mkcolor(102,159,55), &font_32);
}

void main_page_redraw_inner_humidity(const float hum)
{
	char str[3]={'-','-'};
	if(hum>0.0f&&hum<=99.99f)
	{
		snprintf(str,sizeof(str),"%2.0f",hum);
	}
	st7789_write_string(37, 264, str, mkcolor(255,255,255), mkcolor(102,159,55), &font_32);
}

void main_page_redraw_outdoor_city(const char*city)
{
	char str[10];
	snprintf(str,sizeof(str),"%s",city);
	st7789_write_string(128, 165, str, mkcolor(255,255,255), mkcolor(205,166,37), &font_16); 
}

void main_page_redraw_outdoor_temprature(const float tem)
{
	char str[3]={'-','-'};
	if(tem>-10.0f&&tem<=100.0f)
	{
		snprintf(str,3,"%2.0f",tem);//最大允许输出两个字节
	}
	st7789_write_string(148, 213, str, mkcolor(255,255,255), mkcolor(205,166,37), &font_32);
}

void main_page_redraw_outdoor_weather(const int code)
{
//	const image_t =icon; 显示图像的伪代码
//	if(code==0)
//	{
//		icon=&icon_qing;
//	}
//	st7789_draw_image();

    char str[10]={'-','-'};
	if(code==0||code==2||code==38||code==1||code==3)
	{
		snprintf(str,sizeof(str),"%s","qing");
	}
	else if(code==4||code==5||code==6||code==7||code==8)
	{
		snprintf(str,sizeof(str),"%s","duoyun");
	}
//	else 如果给了一个负值就显示NA标志，在阿里巴巴矢量图标库找NA图标
//	{
//		icon=&na;
//	}
	else 
	{
		snprintf(str,sizeof(str),"%s","N|A");
	}
	st7789_write_string(165, 275, str, mkcolor(255,255,255), mkcolor(205,166,37), &font_16);
}

void main_page_redraw_time(struct tm *time_data)
{
	char str[6];
	snprintf(str,sizeof(str),"%02d%c%02d",time_data->tm_hour,(time_data->tm_sec%2)?':':' ',time_data->tm_min);//最大允许输出两个字节
	st7789_write_string(75, 60, str, mkcolor(255,255,255), mkcolor(88,151,207), &font_32);
}

void main_page_redraw_data(struct tm *time_data)
{
	char str[20];
	snprintf(str,sizeof(str),"%04d/%02d/%02d",time_data->tm_year+1900,time_data->tm_mon+1,time_data->tm_mday);//最大允许输出两个字节
	st7789_write_string(56, 108, str, mkcolor(255,255,255), mkcolor(88,151,207), &font_16);
}

void main_page_redraw_weekday(struct tm *time_data)
{
	char str[5];
	snprintf(str,sizeof(str),"%s",
	time_data->tm_wday==0?"Sun":
	time_data->tm_wday==1?"Mon":
	time_data->tm_wday==2?"Tue":
	time_data->tm_wday==3?"Wed":
	time_data->tm_wday==4?"Thu":
	time_data->tm_wday==5?"Fri":
	time_data->tm_wday==6?"Sat":"None");//最大允许输出两个字节
	st7789_write_string(150, 108, str,mkcolor(255,255,255), mkcolor(88,151,207), &font_16);
}


