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

#if !defined(_INC_WBASE_HPP_) && defined(__cplusplus)
#define _INC_WBASE_HPP_

/**
Base class for all classes that embeds handles to different system objects,
such as kernel objects, user objects, SCM objects, registry keys etc, for
short, any object that can me duplicated using DuplicateHandle().

This class has no public constructors. That is because there cannot be any
public destructor since the objects may contain handle to any object and
it is not possible to know how a handle should be closed if all we know is
that it is a handle to something.
*/
class WObjectHandle
{
protected:
    /// The handle to the embedded kernel object.
    HANDLE hObject;

    explicit WObjectHandle(HANDLE handle = NULL)
        : hObject(handle)
    {
    }

public:
    /// Stops keeping track of handle without closing it.
    HANDLE Abandon()
    {
        HANDLE h = hObject;
        hObject = INVALID_HANDLE_VALUE;
        return h;
    }

    /// Returns the handle to the embedded kernel object.
    HANDLE Handle() const
    {
        return hObject;
    }

    /// Returns a new handle duplicated from the embedded. 
    HANDLE NewHandle(BOOL bInheritHandle = FALSE,
        DWORD dwOptions = DUPLICATE_SAME_ACCESS,
        DWORD dwDesiredAccess = 0)
        const
    {
        if (!IsValidHandle(hObject))
            return INVALID_HANDLE_VALUE;

        HANDLE hNew;
        if (!DuplicateHandle(GetCurrentProcess(), hObject, GetCurrentProcess(),
            &hNew, dwDesiredAccess, bInheritHandle, dwOptions))
            return INVALID_HANDLE_VALUE;

        return hNew;
    }

    bool ReCreate(BOOL bInheritHandle = FALSE,
        DWORD dwOptions = DUPLICATE_SAME_ACCESS,
        DWORD dwDesiredAccess = 0)
    {
        if (!IsValidHandle(hObject))
            return false;

        if (!DuplicateHandle(GetCurrentProcess(), hObject, GetCurrentProcess(),
            &hObject, dwDesiredAccess | DUPLICATE_CLOSE_SOURCE,
            bInheritHandle, dwOptions))
        {
            hObject = INVALID_HANDLE_VALUE;
            return false;
        }

        return true;
    }

    /// Returns true if embedded handle is invalid.
    bool operator!() const
    {
        return !IsValidHandle();
    }

    /// Returns true if embedded handle is valid.
    operator bool() const
    {
        return IsValidHandle();
    }

    /// Returns true if this object's handle is valid.
    bool IsValidHandle() const
    {
        return IsValidHandle(hObject);
    }

    /// Returns true if given handle is valid.
    static bool IsValidHandle(HANDLE handle)
    {
        return (handle != INVALID_HANDLE_VALUE) && (handle != NULL);
    }
};

template<typename T> class WUsing
{
public:
    T Object;
    void (*Destructor)(T object);

    WUsing(T object, void (*destructor)(T)) :
        Object(object), Destructor(destructor)
    {}

    ~WUsing()
    {
        if (Object != NULL && Destructor != NULL)
        {
            Destructor(Object);
        }

        Object = NULL;
    }
};

/**
Base class for all kernel object wrapping classes.
Uses CloseHandle() on the embedded handle when object is destroyed.
*/
class WKernelObject : public WObjectHandle
{
public:
    /// Init with existing handle.
    explicit WKernelObject(HANDLE handle = INVALID_HANDLE_VALUE)
        : WObjectHandle(handle)
    {
    }

    /// Init with handle from other object.
    explicit WKernelObject(const WKernelObject &obj)
        : WObjectHandle(obj.Handle())
    {
    }

    /// Closes existing object and init with handle from other object.
    WKernelObject& operator=(const WKernelObject &obj)
    {
        SetHandle(obj.Handle());
        return *this;
    }

	/// Closes existing object and init with supplied handle.
	WKernelObject& operator=(HANDLE handle)
	{
		SetHandle(handle);

		return *this;
	}

	/// Closes existing object and init with supplied handle.
	void SetHandle(HANDLE handle)
	{
		Close();

		hObject = handle;
	}

	/// Closes the handle.
    ~WKernelObject()
    {
        Close();
    }

    bool Duplicate(HANDLE hExisting,
        BOOL bInheritHandle = FALSE,
        DWORD dwOptions = DUPLICATE_SAME_ACCESS,
        DWORD dwDesiredAccess = 0)
    {

        Close();

        if (!DuplicateHandle(GetCurrentProcess(), hExisting, GetCurrentProcess(),
            &hObject, dwDesiredAccess, bInheritHandle, dwOptions))
        {
            hObject = INVALID_HANDLE_VALUE;
            return false;
        }

        return true;
    }

    /// Closes the embedded handle if it is valid.
    bool Close()
    {
        if (!IsValidHandle(hObject))
            return false;

        if (CloseHandle(hObject))
        {
            hObject = INVALID_HANDLE_VALUE;
            return true;
        }
        else
            return false;
    }

};
#endif // _INC_WBASE_HPP_

