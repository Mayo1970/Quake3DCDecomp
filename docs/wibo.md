# Add compiler debugging to stock Wibo

Wibo runs the Windows x86 SHC compiler on Linux. This optional guide adds ways to stop a compiler process and inspect it while it generates Dreamcast code. For normal matching, keep using stock Wibo. To inspect the game itself, use `python3 q3.py asm` or an SH-4 disassembler.

There are two independent features:

- **GDB hooks** let GDB stop when an executable or external DLL enters or leaves memory. Start with these.
- **The pipe debugger** lets a local parent process stop the guest at breakpoints and watched writes, inspect its state and resume it. The guest is the Windows program that Wibo runs.

Stock Wibo's `-D` flag only enables logging. The project ZIP includes no debugger source, patch or binary.

### A prompt for your agent

> Read docs/wibo.md. Build the optional debugger in a separate copy of stock Wibo 1.2.0. Start with the GDB hooks. If I supplied a debugger patch or checkout, use only the debugger change. Verify the hooks and run the full match with both loaders. Keep the original tools intact and report exactly which features you tested.

## What you need

- An x86-64 Linux host with 32-bit support.
- Stock SHC R13 in `local/r13` and stock Wibo in `local/wibo-i686`, for the checks. If either is missing, run `python3 q3.py compiler --fetch`.
- The R11, R27 and `asmsh.exe` files from [README](../README.md#compilers), for the comparison in section 6.
- On Ubuntu 24.04, these build packages: `ca-certificates`, `git`, `cmake`, `ninja-build`, `g++-multilib`, `libc6-dev-i386`, `linux-libc-dev-i386-cross`, `libclang-dev`, `lld` and `python3-venv`.
- `gdb` and `binutils`, for the checks.

Start every shell example in the Quake project folder.

## 1. Get the source

Clone [Wibo 1.2.0](https://github.com/decompals/wibo/tree/1.2.0) into the ignored `local/` directory. Keep all experimental loader files under `local/`, and leave `local/wibo-i686` untouched.

```sh
git clone --depth 1 --branch 1.2.0 https://github.com/decompals/wibo.git local/wibo-debug
git -C local/wibo-debug rev-parse HEAD
```

The second command should print `c1a7d472bd49e5dbaf3fe9aec272461b2e12f68a`. If `local/wibo-debug` already contains your work, inspect it before making changes.

## 2. Add the debugger

If someone gave you a debugger checkout or patch, apply it. Otherwise, write the GDB hooks yourself.

### Apply a supplied change

**From a checkout** that adds the debugger in a single commit, export only that commit's debugger files. Set `fork` to the checkout:

```sh
fork=/path/to/supplied/checkout
rev=$(git -C "$fork" log -1 --diff-filter=A --format=%H -- src/debug_stub.cpp)
git -C "$fork" show --stat "$rev"
```

Check the displayed list against the eight files named in the next command, then export them:

```sh
git -C "$fork" diff --unified=1 "$rev^" "$rev" -- \
  CMakeLists.txt dll/kernel32/processthreadsapi.cpp src/debug_stub.h \
  src/debug_stub.cpp src/debug_stub_darwin.cpp src/loader.cpp src/main.cpp \
  src/modules.cpp > local/debugger.patch
```

Keep `--unified=1`. An earlier, unrelated change in the fork added includes to `src/main.cpp`, and the usual three lines of context would expect one that stock Wibo lacks.

**If you have a standalone patch**, put it at `local/debugger.patch`.

Review the patch and remove any path, heap or process changes unrelated to the debugger. Then apply it:

```sh
git -C local/wibo-debug apply --check "$PWD/local/debugger.patch" &&
  git -C local/wibo-debug apply "$PWD/local/debugger.patch"
```

If the check fails, compare the patch's includes and hook locations with the ones below. The first include in stock `src/main.cpp` is `common.h`. If the patch includes the GDB hooks, go to [Build the loader](#3-build-the-loader) once it is applied.

### Write the GDB hooks

Declare two void functions in namespace `wibo::debugstub`:

| Function | Arguments in order |
|---|---|
| `moduleMapped` | `const char *path`, `uintptr_t base`, `uintptr_t size` |
| `moduleUnmapped` | `uintptr_t base` |

Then make these changes:

| File | Change |
|---|---|
| `src/debug_stub.h` | Declare the hooks. Include `<cstdint>` for the address types. |
| `src/debug_stub.cpp` | Define the Linux hooks with the i386 C calling convention. Mark them `noinline` and `used`. In each, use an empty volatile assembly statement that takes every argument as an input and clobbers memory, so optimization preserves the calls and arguments. On other Linux architectures, make the hooks do nothing. |
| `src/debug_stub_darwin.cpp` | Define hooks that do nothing. |
| `CMakeLists.txt` | Add the matching source to each platform's `target_sources(wibo PRIVATE …)` list. |
| `src/main.cpp` | After the main `loadPE(f, true)` succeeds and the file closes, call `moduleMapped` with the resolved path, actual image base and image size. |
| `src/modules.cpp` | In `loadModuleInternal`, call `moduleMapped` after the external DLL's `loadPE(file, true)` succeeds and the file closes, but before the module takes ownership and resolves its imports. Pass the image base, never the module handle. |
| `src/loader.cpp` | In `Executable::~Executable`, call `moduleUnmapped` inside the non-null image check, immediately before `virtualFree`. |

Include `debug_stub.h` at each call site. `src` is already on the target's include path. Keep the hooks free of side effects.

`moduleMapped` reports the main image and external DLLs loaded from files. It doesn't report embedded DLLs or resource-only loads. After `moduleUnmapped`, discard everything you recorded about that mapping: a later DLL can reuse its base.

## 3. Build the loader

```sh
(
  cd local/wibo-debug || exit 1
  cmake --preset release -DCLANG_ROOT=/usr/lib/llvm-18/lib \
    -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=lld -DWIBO_ENABLE_LTO=OFF \
    -DWIBO_ENABLE_LIBURING=OFF -DWIBO_ENABLE_FIXTURE_TESTS=OFF &&
  cmake --build --preset release --target wibo -j4
)
```

The 32-bit loader is `local/wibo-debug/build/release/wibo`. Keep it unstripped so GDB can resolve the C++ symbols.

CMake downloads dependencies during setup. If it can't find `libclang.so`, set `CLANG_ROOT` to the directory that contains it. The command selects LLVM's linker because the default GNU linker on Ubuntu 24.04 rejects Wibo's image-base flag.

## 4. Check the GDB hooks

Run this and all later checks in the same shell. They use `loader` and `shc`:

```sh
loader="$PWD/local/wibo-debug/build/release/wibo"
shc="$PWD/local/r13"
nm -C "$loader" | grep -E 'debugstub::module(Mapped|Unmapped)'
SHC_LIB="$shc" SHC_TMP=. gdb -q -batch \
  -ex 'break wibo::debugstub::moduleMapped' -ex run -ex 'bt 2' \
  --args "$loader" "$shc/shc.exe"
```

Expect both hook names, then a breakpoint hit with `main` as the caller. GDB needs no Wibo environment variables.

For a GDB-only build, go to [Compare the compiler output](#6-compare-the-compiler-output).

## 5. The pipe debugger

If the change you applied includes the pipe debugger, read the commands, then go to [Check startup and exit](#check-startup-and-exit).

### Commands

Set both `WIBO_DEBUG_IN` and `WIBO_DEBUG_OUT` to inherited file descriptor numbers, in decimal. The parent writes commands to IN and reads replies and events from OUT. Keep compiler output on separate channels, and start with one guest per run.

Messages are ASCII lines ending in a newline. Process IDs and exit codes are decimal. Addresses and lengths are hexadecimal without `0x`.

| Exchange | Shape |
|---|---|
| Startup | `hello pid=<n> image=<name> base=<hex> delta=<hex>` |
| Set stops | `bp <va>`, `watch <va> <length>` → `ok` or `err …` |
| Inspect at a stop | `regs` → `regs eax=… … eip=… efl=…`, `read <va> <length>` → `mem <hex bytes>` |
| Control | `go` resumes, `step` runs one instruction from a stop, `kill` ends the guest. |
| Change state | `setreg <name> <value>` is optional. Use it only in isolated experiments. |
| Events | `stop bp eip=…`, `stop step eip=…`, `stop watch addr=… eip=…`, `fault addr=… eip=…`, `exit code=<n> pid=<n>` |

- `hello` arrives before the guest's entry point runs. Register values mean something only at a later stop.
- Command addresses and reported stop locations use the PE's preferred virtual addresses. Register values are live x86 values.
- `delta` applies only to the main image. Each DLL has its own mapping; use the GDB hooks to track its lifetime.
- For compatibility, allow up to 64 breakpoints, eight watches and 200 bytes per read.
- Keep a watch inside one writable data page. Use only guest addresses known to be valid.
- A controller should time out abandoned runs and close unused pipe ends.

### Implement it

Add two void functions to `wibo::debugstub`:

| Function | Arguments in order |
|---|---|
| `install` | `intptr_t relocationDelta`, `const char *imageName`, `uintptr_t imageBase` |
| `reportExit` | `int code` |

Connect them in these files:

| File | Change |
|---|---|
| `src/debug_stub.h` | Declare both functions. |
| `src/debug_stub.cpp` | Implement them for Linux i386, as described below. |
| `src/debug_stub_darwin.cpp` | Make `reportExit` do nothing. If either debugger variable is present, make `install` explain that the pipe debugger needs Linux i386 and exit with status 2. |
| `src/main.cpp` | Save the relocation delta, the actual base and an owned string with the basename **before** `registerProcessModule` moves the executable and path. Call `install` immediately before `call_EntryProc`, after imports and TLS initialization. |
| `dll/kernel32/processthreadsapi.cpp` | In `exitInternal`, call `reportExit` with the guest exit code after handle cleanup and before `_exit`. |

Then implement the debugger:

1. **Start only on request.** Return from `install` immediately unless both variables are set.
2. **Prepare the signal handlers.** Save the host FS and GS segment selectors and the main image's relocation delta. Set up an alternate signal stack and handlers for SIGTRAP and SIGSEGV.
3. **Restore host state first.** At handler entry, restore the host selectors before using host thread-local state. A compiler-generated stack canary access can occur before the first C++ statement, so keep the small entry functions free of stack-protector prologues and check the generated assembly.
4. **Keep handlers signal-safe.** Use bounded buffers and signal-safe I/O. Avoid allocation, locks, logging and C++ streams.
5. **Greet, then wait.** Send `hello`, then read setup commands until the controller resumes the guest.
6. **Translate addresses once.** Add the relocation delta to a command address to reach live memory. Subtract it from a reported stop location.
7. **Track the pending action.** Keep user steps, breakpoint resumes and watched writes separate. To resume from a breakpoint, restore the original instruction, execute it once and rearm the breakpoint.
8. **Watch writes by page.** Protect the page. On a faulting write, allow one instruction, restore protection and report only writes inside the requested range. Report a fault that no watch caused as `fault`, not `stop watch`.
9. **Detach on command EOF.** Clear outstanding debug state, restore original bytes and page permissions, and let the guest finish. Don't report its exit after detaching.

This design uses process-wide state and assumes 4 KiB pages. Test with a single-threaded fixture first. Test the pipe debugger separately from GDB so they don't compete for the same signals.

[Build the loader](#3-build-the-loader) again before running the checks.

### Check startup and exit

With no arguments, SHC R13 prints help and exits with code 1. This command sends `go` on standard input and shows only debugger events, from descriptor 3:

```sh
printf 'go\n' | timeout 10 env SHC_LIB="$shc" SHC_TMP=. \
  WIBO_DEBUG_IN=0 WIBO_DEBUG_OUT=3 "$loader" "$shc/shc.exe" \
  3>&1 >/dev/null 2>/dev/null || test "$?" -eq 1
```

Require a `hello` naming `shc.exe` and an `exit code=1` with the same PID. Silence fails this check even if the exit code is 1.

Don't use `shc.exe -help` for this test. It can also launch `shcprm.exe`, which inherits both descriptors and waits for its own command.

### Check stepping and writes

This optional test builds a tiny Windows program that writes 1 and then 2 to a variable. It needs Clang and a GNU linker that lists `i386pe` in `ld -V`. The breakpoint and watch checks run in separate processes.

```sh
mkdir -p build/wibo-test
(
  set -e
  cd build/wibo-test
  cat > fixture.c <<'EOF'
volatile unsigned int value;
void fixture(void) {
    value = 1;
    value = 2;
}
EOF
  clang --target=i686-w64-windows-gnu -ffreestanding -O1 -c fixture.c -o fixture.obj
  ld -mi386pe -e _fixture --image-base 0x400000 -o fixture.exe fixture.obj
  entry=$(nm fixture.exe | awk '$3=="_fixture" {print $1}')
  field=$(nm fixture.exe | awk '$3=="_value" {print $1}')
  test -n "$entry" && test -n "$field" || exit 1
  printf 'bp %s\ngo\nregs\nstep\nregs\ngo\n' "$entry" |
    timeout 10 env WIBO_DEBUG_IN=0 WIBO_DEBUG_OUT=3 "$loader" fixture.exe 3>&1 || test "$?" -eq 1
  printf 'watch %s 4\ngo\nread %s 4\ngo\nread %s 4\ngo\n' "$field" "$field" "$field" |
    timeout 10 env WIBO_DEBUG_IN=0 WIBO_DEBUG_OUT=3 "$loader" fixture.exe 3>&1 || test "$?" -eq 1
)
```

First, look for `stop bp` and `stop step` with different instruction pointers. Then expect two `stop watch` events, with `mem 01000000` and `mem 02000000` in that order.

This test doesn't check exit reporting. The fixture returns directly to Wibo 1.2.0, which returns status 1 on that path and bypasses `exitInternal`. [Check startup and exit](#check-startup-and-exit) covers it.

## 6. Compare the compiler output

Leave `WIBO_DEBUG_IN` and `WIBO_DEBUG_OUT` unset: `tools/compiler.py` passes them to Wibo, but doesn't pass on descriptors above 2. Run the match once with each loader:

```sh
SHC_DIR="$shc" WIBO="$PWD/local/wibo-i686" python3 q3.py match
SHC_DIR="$shc" WIBO="$loader" python3 q3.py match
```

Without a game, add `--hash-only` to both commands. Both runs should print the same symbol and byte counts.

`SHC_DIR` selects the stock R13 compiler for both runs, even if a native Kodachi build is installed. It doesn't change where R11 or R27 is found. Each run compares the generated SH-4 code to the US disc, or to recorded hashes with `--hash-only`; neither tests the debugger.
