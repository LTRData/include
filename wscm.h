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

#ifndef _WSCM_H_
#define _WSCM_H_

class WSCObject
{
    SC_HANDLE handle;

public:
    SC_HANDLE Handle()
    {
        return handle;
    }

    operator bool()
    {
        return handle != NULL;
    }

    bool operator !()
    {
        return handle == NULL;
    }

    void Close()
    {
        if (handle != NULL)
        {
            CloseServiceHandle(handle);
            handle = NULL;
        }
    }

    void Swap(WSCObject &Other)
    {
        auto h = handle;
        handle = Other.handle;
        Other.handle = h;
    }

    WSCObject(SC_HANDLE ExistingHandle)
        : handle(ExistingHandle) {}

    ~WSCObject()
    {
        Close();
    }
};

class WSCManager : public WSCObject
{
public:
    WSCManager(LPCTSTR ComputerName = NULL,
        LPCTSTR DatabaseName = NULL,
        DWORD Access = SC_MANAGER_ALL_ACCESS)
        : WSCObject(OpenSCManager(ComputerName,
        DatabaseName, Access)) {}
};

class WSCService : public WSCObject
{
public:
    /// Open an existing service
    WSCService(SC_HANDLE ServiceHandle,
        LPCTSTR ServiceName,
        DWORD Access = SC_MANAGER_ALL_ACCESS)
        : WSCObject(OpenService(ServiceHandle,
        ServiceName, Access)) {}

    /// Create a new existing service
    WSCService(
        IN            SC_HANDLE hSCManager,
        IN            LPCTSTR lpServiceName,
        IN OPTIONAL   LPCTSTR lpDisplayName,
        IN            DWORD dwDesiredAccess,
        IN            DWORD dwServiceType,
        IN            DWORD dwStartType,
        IN            DWORD dwErrorControl,
        IN OPTIONAL   LPCTSTR lpBinaryPathName = NULL,
        IN OPTIONAL   LPCTSTR lpLoadOrderGroup = NULL,
        OUT OPTIONAL  LPDWORD lpdwTagId = NULL,
        IN OPTIONAL   LPCTSTR lpDependencies = NULL,
        IN OPTIONAL   LPCTSTR lpServiceStartName = NULL,
        IN OPTIONAL   LPCTSTR lpPassword = NULL
        )
        : WSCObject(CreateService(
        hSCManager, lpServiceName, lpDisplayName,
        dwDesiredAccess, dwServiceType, dwStartType,
        dwErrorControl, lpBinaryPathName, lpLoadOrderGroup,
        lpdwTagId, lpDependencies, lpServiceStartName, lpPassword)) {}
};

#endif // _WSCM_H_