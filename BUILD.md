# Building with the shared headers

## Build ownership

There is no standalone solution, makefile, package or automated test suite in this repository. A successful build means an identified consumer has compiled and linked the affected code using its own configuration. [libsrc](https://github.com/LTRData/libsrc) supplies selected non-inline implementations; [props](https://github.com/LTRData/props) supplies shared Visual C++ settings.

Use the Windows compiler and SDK/WDK requested by the consumer. Editing on Linux or FreeBSD does not imply that these Windows-specific headers can be compiled against a native Unix SDK.

## Example consumer layout

For projects using the sibling-relative paths, arrange checkouts like this:

```text
src/
  include/
  libsrc/
  props/
  rawcopy/
```

Clone or update the companion repositories independently. Record their revisions when reproducing a build. Other projects may use a different layout or historical absolute paths; inspect the actual project and imported property sheets rather than assuming a common setup.

The current [rawcopy](https://github.com/LTRData/rawcopy) project uses `../props/winstrct.props`, which appends `..\\include` to the compiler include path and adds `..\\lib\\$(PlatformTarget)` to the library search path. It also imports other property sheets, sets `NO_WINSTRCT_LIB_IMPORT=1` in its local Properties.props, and directly compiles three files from libsrc. These repositories do not supply a prebuilt winstrct/winstrcp library or the Windows SDK.

For an example integration build, use a Visual Studio Developer Command Prompt with the required x64 v143 tools, Windows SDK 10.0.19041.0, and any dependencies required by the consumer. From the rawcopy checkout:

```bat
msbuild rawcopy.sln /m /p:Configuration=Debug /p:Platform=x64
```

This command corresponds to a checked-in solution configuration; it is not a standalone include build. Rawcopy's other configurations use different toolsets (Win32 v141, ARM v120, ARM64 v141); its Release configurations reference a maintainer-specific signing property sheet. Check the current consumer README and project for changes. Do not obtain or invent signing credentials to enable a development build.

## Headers and linking

- Respect include-path order and required preceding declarations. Headers such as `stdint.h`, `intrin.h`, `unistd.h`, `sys/*` and the empty placeholders can shadow SDK, CRT or third-party headers. Do not add this entire directory globally to an unrelated toolchain.
- Match the consumer's `UNICODE`, `_UNICODE`, `_WIN32_WINNT`, architecture and runtime/compiler definitions. Check both the C and C++ branches where applicable.
- With MSVC, winstrct.h requests kernel32 and user32 as well as winstrcp.lib and winstrct.lib by default. `NO_WINSTRCT_LIB_IMPORT` suppresses the last two requests, not the need for implementations. Link the matching sources or libraries and their actual dependencies. Avoid duplicate definitions.
- Do not substitute `bjy/ntdll.h` for root `ntdll.h`. The two serve distinct consumers. The legacy crtdll.dll declarations in minwcrtlib.h are not a replacement for every modern CRT header.
- The Raptor header retains upstream configure placeholders. Use the appropriately configured upstream interface if the consumer requires it.

## Verification

Compile and link the actual affected consumer with the intended include order, warnings and architecture. For a small isolated regression, a temporary translation unit or harness can exercise a particular header with the same compiler options; a generic include-all test is not a meaningful requirement for this collection.

Test the changed behavior separately from compilation. For I/O, prefer disposable files and controlled error cases; for privileged/native operations, use isolated Windows test environments. Use representative old toolchains or OS versions when a change depends on them, or explicitly record that they are unverified. Report exact commands, revisions, warnings/errors and results. Do not infer runtime compatibility from a successful link.

## Shared Windows/Unix checkouts

The committed .gitattributes currently uses `* text=auto`. For a checkout accessed physically from both Windows and Linux/FreeBSD, inspect `git ls-files --eol` and `git diff --summary` before assuming modified files contain code changes. If the shared filesystem reports unreliable executable bits or differing line-ending defaults, the following optional checkout-local settings are useful:

```sh
git config --local core.fileMode false
git config --local core.autocrlf input
```

Only disable file mode tracking when appropriate for that filesystem. Intentional executable-bit changes then need explicit staging. The companion libsrc repository additionally enforces LF via its own .gitattributes. Do not overwrite or renormalize working files until genuine local edits have been identified and preserved.

## Historical generated documentation

Doxyfile describes WinStructured 1.10. Its input paths include historical sibling c/cpp directories and werrlog.hpp, not all of which exist in the current layout. Adapt these paths locally for the version being documented; do not claim a complete documentation build until it has run.
