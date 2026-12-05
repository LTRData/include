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

#ifndef _INC_WSHELL_
#define _INC_WSHELL_

#include <windows.h>
#include <shellapi.h>

// Encapsulated NOTIFYICONDATA
struct WNotifyIconData : public NOTIFYICONDATA
{
   BOOL Add()
   {
      return Shell_NotifyIcon(NIM_ADD, this);
   }

   BOOL Delete()
   {
      return Shell_NotifyIcon(NIM_DELETE, this);
   }

   BOOL Modify()
   {
      return Shell_NotifyIcon(NIM_MODIFY, this);
   }

   void SetIcon(HICON __hIcon)
   {
      if (__hIcon)
      {
         hIcon = __hIcon;
         uFlags |= NIF_ICON;
      }
      else
      {
         hIcon = __hIcon;
         uFlags &= ~NIF_ICON;
      }
   }

   void SetMessage(UINT __uCallbackMessage)
   {
      if (__uCallbackMessage)
      {
         uCallbackMessage = __uCallbackMessage;
         uFlags |= NIF_MESSAGE;
      }
      else
      {
         uCallbackMessage = __uCallbackMessage;
         uFlags &= ~NIF_MESSAGE;
      }
   }

   void SetTip(const char *__szTip)
   {
      if (__szTip)
      {
         strncpyn(szTip, __szTip, sizeof szTip);
	 szTip[sizeof(szTip)-1] = 0;
         uFlags |= NIF_TIP;
      }
      else
      {
         szTip[0] = '\x00';
         uFlags &= ~NIF_TIP;
      }
   }

   WNotifyIconData(HWND __hWnd, UINT __uID = 0)
   {
      cbSize = sizeof(NOTIFYICONDATA);
      hWnd = __hWnd;
      uID = __uID;
   }
};
#endif // _INC_WSHELL_
