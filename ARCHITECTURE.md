# Shared header architecture

## Relationship to other repositories

WinStructured is a reusable collection of C and C++ native Windows helpers, originally developed over many years. This checkout contains its declarations, inline implementations and additional porting headers. [libsrc](https://github.com/LTRData/libsrc) contains the portions that are not suitable for inline definitions. [props](https://github.com/LTRData/props) provides optional consumer build settings. Consumers select the relevant parts rather than depend on one monolithic WinStructured runtime.

```text
Native Windows consumer
  |-- include/       declarations, inline helpers, interface definitions
  |-- libsrc/        selected non-inline implementations (when needed)
  |-- props/         optional MSVC configuration
  +-- Windows SDK/CRT and system DLLs, external dependencies as required
```

The same logical library can be used through source inclusion or separately built matching libraries. Its original design and historical compiler support are relevant constraints, not evidence that every configuration is currently supported.

## Main areas

| Area | Headers and responsibilities |
| --- | --- |
| Common utilities | winstrct.h / winstrct.hpp: C and C++ utilities, error reporting, allocation and API wrappers |
| Object wrappers | wbase.hpp and specialized wreg.hpp, wscm.h, wsync.h, wthread.hpp: manage Windows objects and handles |
| File and stream I/O | wio.h, wfilemap.h, wfind.h, wntfind.h, ntfileio.hpp: file/pipe operations, overlapped I/O, mapping and directory enumeration |
| Console and formatting | wconsole.h, wstring.h, wtime.h, werrlog.h: console, string/encoding and time/error helpers |
| Windows subsystems | wntsecur.h, wpdh.h, wshell.h, wfilever.h, wcomm.h: security, counters, shell, version data and communications |
| Networking | wsocket.hpp, tcproute.hpp: sockets and proxy connections |
| System interfaces | ntdll.h: native declarations for ntdll.dll; minwcrtlib.h: legacy crtdll.dll declarations |
| Portability | unistd.h, sys/*, machine/*, stdint.h and related compatibility headers: selected adaptations and declarations for Windows |
| Imported material | bjy/ntdll.h, bzlib.h, raptor2/raptor2.h and licensed BSD-derived headers: separate upstream provenance and terms |

## Declaration and implementation boundary

Prefer one canonical declaration with its inline or non-inline implementation at the appropriate layer. Keep C linkage and compiler-specific calling conventions consistent. Do not expose implementation-only dependencies merely for convenience. Code placed inline must remain safe for inclusion in multiple translation units. Functions requiring separate compilation belong in the companion source collection where appropriate.

Windows wrappers encode resource ownership and error behavior, not just signatures. For example, WKernelObject in wbase.hpp closes its handle on destruction; WOverlapped and WOverlappedIOC in wio.h include OVERLAPPED state and event handling. Review copying, lifetime, ownership transfer and completion behavior before changing wrappers. Respect the corresponding libsrc functions' contracts, including character encoding and error state.

## Native interfaces and ABI

Root ntdll.h and minwcrtlib.h are independently maintained interface collections derived through research, reverse engineering, documentation and examples. They deliberately describe particular DLL interfaces, not necessarily the current SDK. Verify structure packing, alignment, pointer widths, calling convention, imported symbols and constants against applicable target-specific evidence. Some declarations and inline helpers depend on architecture or compiler definitions. A declaration's presence does not establish that its export exists on every Windows version.

The separately sourced bjy/ntdll.h is not interchangeable with root ntdll.h. Preserve existing provenance and avoid indiscriminate synchronization with external headers.

## Compatibility is selective

The POSIX-style files redirect includes, define compatible types and constants, or implement limited adapters over Win32/CRT APIs. They do not constitute a POSIX subsystem. For example, pread/pwrite in unistd.h use seek and read/write calls and therefore change the descriptor position; O_NONBLOCK is defined as zero there. These are compatibility boundaries that require consumer-specific reasoning, not guarantees of POSIX semantics. Empty headers do not implement an API.

Keep the porting layer separate from normal Windows API helpers. Avoid accidental use of compatibility headers instead of real Unix or modern SDK headers through include search order.

## Provenance boundaries

[README.md](README.md) records the file-specific licensing. Original WinStructured and porting headers have full MIT notices. The system-interface headers grant MIT only for original contributions; imported files retain separate terms. Source reuse across repositories must preserve those distinctions, not assume a repository-wide MIT grant.
