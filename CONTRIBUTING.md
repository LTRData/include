# Contributing to WinStructured headers

Changes to these headers may affect several independently maintained applications. Read [AGENTS.md](AGENTS.md), [ARCHITECTURE.md](ARCHITECTURE.md) and [BUILD.md](BUILD.md) before proposing a change.

## Scope and compatibility

Describe the consumer problem, target toolchain and operating system, affected header and relevant preprocessor configuration. Prefer focused corrections in the shared layer where appropriate. Avoid broad reformatting, automatic SDK replacement, mass modernization or removal of historical compatibility paths without a concrete reason and maintainer agreement.

Preserve public API/ABI and existing behavior unless a deliberate compatibility change is agreed. Document the implications for C and C++ consumers, pointer sizes, structure layouts, ownership and A/W variants. Where a companion implementation in [libsrc](https://github.com/LTRData/libsrc) must change, prepare coordinated PRs and explain ordering or compatibility requirements. Avoid duplicate workarounds in individual consumers.

For native or POSIX interface claims, identify the applicable documentation or specification version/section and distinguish normative requirements from observed behavior. When relying on reverse engineering or experiments, record the target OS/architecture, evidence and limitations. Do not claim unsupported behavior is a defect solely because a name matches an external API.

## Validation

Supply a focused reproduction or regression test in an appropriate consumer or temporary harness when practical. Compile/link with the actual consumer configuration; test runtime behavior where relevant. Include exact revisions and commands, results, warnings, failures and skipped configurations. Keep warning handling and existing tests intact. Code style follows the affected code and consuming build rules.

## Licensing and imported material

Original files carry the full MIT license notice to support reuse of individual files. Preserve copyright and permission notices when copying or editing them. Do not add a blanket repository license, remove existing third-party terms or extend the MIT grant in mixed-provenance system headers to material not owned by the contributor.

Identify any new external material, source/version, applicable terms and redistribution requirements before inclusion. If provenance or permission cannot be established, raise the question rather than silently relabeling the material. See the licensing table in [README.md](README.md).

## Pull requests

Explain the change and its compatibility impact, include validation evidence, and keep unrelated files out of the PR. Link the companion repository PR where necessary. Report remaining uncertainties openly. Maintainers decide merges, release configuration, signing and publication; development verification should not require private signing material.
