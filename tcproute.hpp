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

#ifndef _INC_TCPROUTE_HPP_
#define _INC_TCPROUTE_HPP_

#include <winstrct.h>

#include <werrlog.h>

#define TCP_PACKET_SIZE    32768
#define UDP_PACKET_SIZE    1024  // If can't get size using ioctlsocket

/**
   Used to forward TCP connection through a socks firewall, transparent to the
   connecting application. Socks server name is specified in the environment
   variable TCPROUTE_SOCKSADDRESS, an optional port in TCPROUTE_SOCKSPORT and
   the socks version level i TCPROUTE_SOCKSVERSION.
*/
SOCKET
ConnectTCPSocksProxy(LPCSTR szServer,
		     LPCSTR szService);

/**
   Used to forward TCP connection through a socks firewall, transparent to the
   connecting application. Socks server name is specified in the environment
   variable TCPROUTE_SOCKSADDRESS, an optional port in TCPROUTE_SOCKSPORT and
   the socks version level i TCPROUTE_SOCKSVERSION.
*/
SOCKET
ConnectTCPSocksProxyWithLookup(LPCSTR szServer,
			       LPCSTR szService);

SOCKET
ConnectTCPHttpProxy(LPCSTR szServer,
		    LPCSTR szService);

SOCKET
ConnectTCPHttpProxyWithLookup(LPCSTR szServer,
			      LPCSTR szService);

#endif // _INC_TCPROUTE_HPP_
