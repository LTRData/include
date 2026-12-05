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

#ifndef _INC_WPDH_
#define _INC_WPDH_

#include <windows.h>

#ifdef __cplusplus
#include <wbase.h>

#ifndef EXTERN_C
#define EXTERN_C extern "C"
#endif

/**
Base class for all kernel object wrapping classes.
Uses CloseHandle() on the embedded handle when object is destroyed.
*/
class WPDHQuery : public WObjectHandle
{
public:
    explicit WPDHQuery(PDH_HLOG hDataSource,
        DWORD_PTR dwUserData = 0)
    {
        PDH_STATUS status = PdhOpenQueryH(hDataSource, dwUserData, &hObject);
        if (status != NO_ERROR)
        {
            SetLastError(status);
            hObject = NULL;
        }
    }

    explicit WPDHQuery(LPCWSTR szDataSource = NULL,
        DWORD_PTR dwUserData = 0)
    {
        PDH_STATUS status = PdhOpenQueryW(szDataSource, dwUserData, &hObject);
        if (status != NO_ERROR)
        {
            SetLastError(status);
            hObject = NULL;
        }
    }

    explicit WPDHQuery(LPCSTR szDataSource,
        DWORD_PTR dwUserData = 0)
    {
        PDH_STATUS status = PdhOpenQueryA(szDataSource, dwUserData, &hObject);
        if (status != NO_ERROR)
        {
            SetLastError(status);
            hObject = NULL;
        }
    }

    /// Init with existing handle.
    explicit WPDHQuery(PDH_HQUERY handle)
        : WObjectHandle(handle)
    {
    }

    /// Init with handle from other object.
    explicit WPDHQuery(const WPDHQuery& obj)
        : WObjectHandle(obj.Handle())
    {
    }

    /// Closes existing object and init with handle from other object.
    WPDHQuery& operator=(const WPDHQuery& obj)
    {
        SetHandle(obj.Handle());
        return *this;
    }

    /// Closes existing object and init with supplied handle.
    WPDHQuery& operator=(PDH_HQUERY handle)
    {
        SetHandle(handle);

        return *this;
    }

    /// Closes existing object and init with supplied handle.
    void SetHandle(PDH_HQUERY handle)
    {
        Close();

        hObject = handle;
    }

    /// Closes the handle.
    ~WPDHQuery()
    {
        Close();
    }

    /// Closes the embedded handle if it is valid.
    bool Close()
    {
        if (!IsValidHandle(hObject))
            return false;

        if (PdhCloseQuery(hObject) == NO_ERROR)
        {
            hObject = INVALID_HANDLE_VALUE;
            return true;
        }
        else
            return false;
    }

};

#endif // __cplusplus

#endif // _INC_WIO_

