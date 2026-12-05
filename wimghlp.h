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

#ifndef _INC_WIMAGEHLP_
#define _INC_WIMAGEHLP_

#ifndef _IMAGEHLP_
#  include <imagehlp.h>
#endif

class WMappedImage : public LOADED_IMAGE
{
   protected:
   bool bGood;

   public:
   operator bool() const
   {
      return bGood;
   }

   WMappedImage(LPSTR ImageName, LPSTR DllPath, BOOL DotDll, BOOL ReadOnly)
   {
      ZeroMemory(this, sizeof *this);
      bGood = MapAndLoad(ImageName, DllPath, this, DotDll, ReadOnly) == TRUE;
   }

   ~WMappedImage()
   {
      if (bGood)
         UnMapAndLoad(this);
   }
};

#endif // _INC_WIMAGEHLP_

