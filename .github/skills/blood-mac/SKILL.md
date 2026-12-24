---
name: blood-mac
description: Turn a plain-language app idea into a native 68000 Macintosh application for System 7. Write Blood, compile through wasm2c and Retro68, package an HFS floppy, and test in Infinite Mac. Use when someone asks to manifest, build, port, or test a classic Mac app.
---

# Manifest Macintosh

Use the user's description as the brief. Write the Blood code yourself. The agent running this skill supplies the AI. The web demo, GitHub Models credentials and a Codespace are optional.

Example request: “Make a System 7 tally counter with large plus and minus buttons, keyboard shortcuts and a reset button. Test it on a Mac Plus.”

## Choose the smallest useful app

Identify the main action, what the user should see when it succeeds, and one edge case. For the counter, check that clicking plus increments the number and that minus at zero leaves it at zero. Ask only about missing decisions that materially change the app. Otherwise choose sensible defaults and build it.

Target a 4 MB Macintosh Plus with a 512 × 342 monochrome screen. Use one window, normally at most 450 × 270 content pixels. Keep the primary action visible, use readable labels, and offer keyboard equivalents for pointer controls where practical.

## Locate the toolchain

Work from the root of [Manifest Macintosh](https://github.com/ryancnelson/manifest-macintosh). If the skill is installed separately, use an existing checkout or clone the repository when accessible. The runtime and build scripts are required. If access is unavailable, identify the missing files and provide any source you can write.

Read the closest working example and the local service declarations before generating code.

- [Welcome](../../../examples/Welcome.blood) shows the entry point, counter and event loop.
- [Mosaic](../../../examples/Mosaic.blood) shows clickable regions, dragging and pattern drawing.
- [Undertow](../../../examples/Undertow.blood) shows timers, sprite drawing and keyboard input.
- [Desk declarations](../../../runtime/desk.blood) define signatures and constants. [The Toolbox adapter](../../../runtime/port.c) determines which calls work on System 7.

## Write the program

Choose a fresh filename such as `examples/Tally.blood`. Use an ASCII letter followed by up to 29 letters, digits or underscores. Preserve existing examples unless the user wants to edit one.

Start from this shape and replace the contents with the requested behavior.

```blood
namespace app

fn run() -> u32 needs { Desk } {
    if Desk.window(246, 112, "Tally") == 0 { return 1 }
    Desk.fill(0, 0, 246, 112, WHITE)
    Desk.text(12, 12, "Click or press Space", BLACK)
    let count: u32 = 0
    while true {
        Desk.fill(12, 42, 220, 20, WHITE)
        Desk.number(12, 42, count, BLACK)
        let e = Desk.event()
        if e == 0 || e == CLOSED { break }
        if e == DOWN || (e == KEY && Desk.key() == 32) {
            count += 1
        }
    }
    0
}
```

The build supplies the Desk service, constants and exported entry point. Define them only once. Keep application logic in Blood.

- Draw using `fill`, `frame`, `text`, `number`, `width`, `mono`, `pattern` and `bitmap`. Coordinates are relative to the window. Use short ASCII labels. Pad bitmap rows to 16-bit words, high bit first.
- Use `event()` for blocking input or `wait(ms)` with `millis()` for animation. Both present the drawing buffer. Use `show()` to present explicitly. Handle close and guard unsigned subtraction. Read `key()` on KEY and `x()` and `y()` on DOWN or DRAG.
- Budget one fixed 64 KiB Wasm page including a 16 KiB stack. Favor bounded arrays and 32-bit integers. The current Mac adapter has silent beep and no file service or multiwindow support. Explain any feature affected by these limits.

## Build and verify

Use an existing Docker environment with Linux amd64 support. Check `docker info` and the images referenced by `setup`. Run `./setup` when those images are missing. Initial setup downloads several gigabytes. Never start paid infrastructure solely to run this skill.

```sh
./build examples/Tally.blood
test -s out/Tally.dsk
```

The [build script](../../../build) checks [Blood](https://github.com/anomalyco/blood), emits freestanding wasm32, translates it with [WABT wasm2c](https://github.com/WebAssembly/wabt), applies the big-endian fixes and links QuickDraw code through [Retro68](https://github.com/autc04/Retro68). The resulting HFS floppy holds a native application. The guest needs no Wasm interpreter.

Require a successful build before accepting the disk. An older file may survive a failed build. Inspect the current `out/work.*` directory for intermediate files. Fix the first concrete failure and rebuild. For unsupported imports, check the adapter. For memory overflow, reduce buffers. For missing images or a stopped Docker daemon, report the environment issue separately from source errors. If an HFS reader is available, verify the application has type `APPL` and a nonempty resource fork.

## Test in the browser

When browser controls and file selection are available, use [Infinite Mac](https://infinitemac.org/) or the user's requested emulator.

1. Open a custom configuration. Choose Mac Plus, 4 MB and a compatible System 7 startup disk.
2. Keep that system disk. Add a second disk with **+**, choose **Disk File…**, and select only the generated `.dsk`. This floppy is application-only.
3. Click **Run** and wait for Finder. Open the floppy and double-click the application. Use fresh screenshots for canvas coordinates and focus the emulator before typing.
4. Exercise the main action, edge case and quit. Compare visible results with the brief. Capture a useful screenshot if possible. If behavior is wrong, fix the source, rebuild and mount the new disk in a fresh session.
5. If the browser cannot access the build filesystem, deliver the disk with the mounting steps. Distinguish a compiled app from one observed working in Finder.

## Deliver

Provide the `.blood` source, the application floppy, concise controls, and the behaviors actually verified. Mention any untested features. Include a screenshot or live preview when available. Keep ROMs, operating systems, credentials, and personal disk images out of the deliverables.
