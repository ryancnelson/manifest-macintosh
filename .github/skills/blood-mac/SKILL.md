---
name: blood-mac
description: Create a native System 7 Macintosh app from a description using Blood, wasm2c and Retro68.
---

Read examples/Welcome.blood and runtime/desk.blood. Check runtime/port.c for implemented calls. Start with a small single window and an event loop handling CLOSED. Use examples/Mosaic.blood for pointer input and examples/Undertow.blood for timed events. Stay within 450 by 270 pixels and 64 KiB of Wasm memory. Use ASCII labels.

Save a new file in examples with an alphanumeric name starting with a letter. Run ./build examples/Name.blood and correct compile errors. If the tool images are missing, run ./setup first. Do not upload user files, tokens or system software.

Test the resulting out/Name.dsk where browser tools allow. On Infinite Mac select a custom Mac Plus using System 7, keep the system disk, and add the application disk as a second drive. Open it in Finder and exercise the main action and quit. Report exactly what ran, including any limits on file selection or canvas input. Deliver the source and app-only floppy.
