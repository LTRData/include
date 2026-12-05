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

#ifndef _WCOMM_H
#define _WCOMM_H

#include <windows.h>

/// Enhanced DCB stucture with encapsulated API functions.
struct WDCB : public DCB
{
   /// Initialize data members using device state.
   BOOL Get(HANDLE hComm)
   {
      return GetCommState(hComm, this);
   }

   /// Initialize device using data members.
   BOOL Set(HANDLE hComm)
   {
      return SetCommState(hComm, this);
   }

   /// Convert pointer to DCB.
   WDCB(DCB &dcb)
   {
      *(DCB*)this = dcb;
   }

   /// Fills data members using MODE command line style parameter string.
   BOOL Build(LPCTSTR lpDef)
   {
      ZeroMemory(this, sizeof *this);
      DCBlength = sizeof(DCB);   // Init length member
      return BuildCommDCB(lpDef, this);
   }

   /// Empty stucture constructor.
   WDCB()
   {
      ZeroMemory(this, sizeof *this);
      DCBlength = sizeof(DCB);   // Init length member
   }

   /// Construct or assign from MODE command line style parameter string.
   WDCB(LPCTSTR lpDef)
   {
      Build(lpDef);
   }

   /// Construct or assign from handle to open device.
   WDCB(HANDLE hComm)
   {
      Get(hComm);
   }
};

/// Enhanced COMMPROP stucture with encapsulated API functions.
struct WCommProp : public COMMPROP
{
   /// Initialize data members using device properties.
   BOOL Get(HANDLE hComm)
   {
      ZeroMemory(this, sizeof *this);
      return GetCommProperties(hComm, this);
   }

   /// Converts pointer to COMMPROP.
   WCommProp(COMMPROP &cp)
   {
      *(COMMPROP*)this = cp;
   }

   /// Empty stucture constructor.
   WCommProp()
   {
      ZeroMemory(this, sizeof *this);
   }

   /// Construct or assign from handle to open device.
   WCommProp(HANDLE hComm)
   {
      Get(hComm);
   }
};

/// Enhanced COMMTIMEOUTS stucture with encapsulated API functions.
struct WCommTimeouts : public COMMTIMEOUTS
{
   /// Initialize data members using device state.
   BOOL Get(HANDLE hComm)
   {
      return GetCommTimeouts(hComm, this);
   }

   /// Initialize device using data members.
   BOOL Set(HANDLE hComm)
   {
      return SetCommTimeouts(hComm, this);
   }

   /// Constructs from COMMCONFIG.
   WCommTimeouts(COMMTIMEOUTS &ct)
   {
      *(COMMTIMEOUTS*)this = ct;
   }

   /// Constructs or assigns from file handle.
   WCommTimeouts(HANDLE hComm)
   {
      Get(hComm);
   }

   /// Empty constructor.
   WCommTimeouts()
   {
      ZeroMemory(this, sizeof *this);
   }
};

/// Enhanced COMMCONFIG stucture with encapsulated API functions.
struct WCommConfig : public COMMCONFIG
{
   /// Initialize data members using device state.
   BOOL Get(HANDLE hComm)
   {
      ZeroMemory(this, sizeof *this);
      dwSize = sizeof(COMMCONFIG);
      return GetCommConfig(hComm, this, &dwSize);
   }

   /// Initialize device using data members.
   BOOL Set(HANDLE hComm)
   {
      return SetCommConfig(hComm, this, sizeof(COMMCONFIG));
   }

   /// Initialize data members using default settings of device name.
   BOOL Get(LPCTSTR lpszName)
   {
      ZeroMemory(this, sizeof *this);
      dwSize = sizeof(COMMCONFIG);
      return GetDefaultCommConfig(lpszName, this, &dwSize);
   }

   /// Initialize device defaults (by name) using data members.
   BOOL Set(LPCTSTR lpszName)
   {
      return SetDefaultCommConfig(lpszName, this, sizeof(COMMCONFIG));
   }

   /// Construct from COMMCONFIG
   WCommConfig(COMMCONFIG &cc)
   {
      *(COMMCONFIG*)this = cc;
   }

   /// Empty stucture constructor
   WCommConfig()
   {
      ZeroMemory(this, sizeof *this);
   }

   /// Construct or assign from handle to open device.
   WCommConfig(HANDLE hComm)
   {
      Get(hComm);
   }

   /// Construct or assign from name of device.
   WCommConfig(LPCTSTR lpszName)
   {
      Get(lpszName);
   }
};
#endif

