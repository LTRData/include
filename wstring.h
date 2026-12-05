/*
 * Copyright (c) Olof Lagerkvist, LTR Data
 *
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef _INC_WSTRING_H
#define _INC_WSTRING_H

#ifndef EXTERN_C
#  ifdef _cplusplus
#    define EXTERN_C extern "C"
#  else
#    define EXTERN_C
#  endif
#endif

#ifdef _MSC_VER
#  pragma comment(lib, "winstrct.lib")
#endif

#define KEY_HOME        0x4700
#define KEY_END         0x4F00
#define KEY_PGUP        0x4900
#define KEY_PGDN        0x5100
#define KEY_LEFT        0x4B00
#define KEY_RIGHT       0x4D00
#define KEY_UP          0x4800
#define KEY_DOWN        0x5000
#define KEY_CTRLENTER   0x000A
#define KEY_ENTER       0x000D
#define KEY_ESCAPE      0x001B
#define KEY_INSERT      0x5200
#define KEY_DELETE      0x5300
#define KEY_BACKSP      0x0008
#define KEY_CTRLINSERT  0x9200
#define KEY_CTRLDELETE  0x9300
#define KEY_CTRLZ       0x001A
#define KEY_ALTX        0x2D00
#define KEY_ALTBACKSP   0x0E00

EXTERN_C char *strltrm(char *);
EXTERN_C char *strrtrm(char *);
EXTERN_C char *strtrm(char *);
EXTERN_C char *memstr(char *, const char *, size_t);
EXTERN_C LPWSTR memwcs(LPWSTR, LPCWSTR, size_t);

#endif // _INC_WSTRING_
