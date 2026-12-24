# Manifest Macintosh — Retro Apps for Classic Mac OS 7

Describe an app to your AI coding agent and build it for **System 7**, Apple’s classic Macintosh operating system from 1991. The target is a Macintosh Plus with a Motorola 68000 processor, 4 MB of RAM and a 512 × 342 black-and-white display.

**Christmas Eve update 🎄**

I’m writing this on my iPhone on Christmas Eve, so for now we’re sharing just the [blood-mac AI skill](.github/skills/blood-mac/SKILL.md). We’re working on getting the full demo running in GitHub Codespaces or AWS CloudShell.

## From prompt to Mac Plus

> make a space invaders clone on a Mac plus os7 machine

[**Undertow**](examples/Undertow.blood) is an underwater arcade shooter written in Blood. Here it is running offline on my iPhone, on an emulated Macintosh Plus running System 7.0.1.

[![Undertow’s title screen on the System 7 desktop in Nugget Pocket, with touch controls and the Offline ready indicator](docs/undertow-system-7.webp)](https://bsky.app/profile/ryan.net/post/3n5eujcjqzc2t)

[See the original post on Bluesky](https://bsky.app/profile/ryan.net/post/3n5eujcjqzc2t)

## How it works

The agent writes the app in Blood. The Blood compiler produces WebAssembly, WABT’s `wasm2c` translates it to C, and Retro68 builds a native 68k application and packages it on an HFS floppy image (`.dsk`).

Open the floppy in Finder on a compatible classic Mac running System 7. On a modern Mac, PC or phone, use an emulator such as [Infinite Mac](https://infinitemac.org/).

## Experimental cloud demo

<details>
<summary>GitHub Codespaces development notes (setup still in progress)</summary>

[Open in GitHub Codespaces](https://codespaces.new/ryancnelson/manifest-macintosh?quickstart=1)

1. Open the Codespaces link in Safari, sign in, review your remaining quota and choose the smallest available x86 machine. GitHub can charge for compute and storage beyond your included quota. Initial setup pulls several GB to the cloud machine.
2. When setup completes, open **Ports → Manifest Macintosh (8000)** in the browser. Keep the port private. If the preview is unavailable, run `./setup && ./start` in the Codespace terminal. Check `out/demo.log` for startup errors.
3. Tap **Welcome** for a counter, **Mosaic** for a pixel editor, or **Undertow** for an arcade game. Download the .dsk to Files.
4. In Infinite Mac choose a custom Mac Plus with 4 MB and System 7. Add a second disk using +, select Disk File and choose the .dsk. Run the Mac, then open the application from Finder. The floppy contains an app only.
5. Stop the Codespace from [your dashboard](https://github.com/codespaces) to end compute usage. Download your work and delete the Codespace when finished to end storage usage.

### GitHub Models

The prompt box calls GitHub Models. The demo tries MODELS_TOKEN first, then GITHUB_TOKEN. The default Codespaces token may lack Models read permission. If necessary, create a fine-grained GitHub token with Models read permission and save it as a [Codespaces secret](https://github.com/settings/codespaces) named MODELS_TOKEN restricted to this repository. Restart the Codespace. Never paste credentials into prompts or source files. Model access, quotas, and availability depend on the account. The default model is openai/gpt-4.1-mini. Set MODEL to override it.

Generated code may fail to compile. You can also ask a coding agent to follow [the skill](.github/skills/blood-mac/SKILL.md), then run `./build examples/Welcome.blood` with your own filename. Review generated programs before opening them. Builds use disposable network-disabled containers for compilation. Keep this single-user development service private.

</details>

## Implementation

The single-window Toolbox adapter implements the drawing and input operations used by the samples. Use a fixed 64 KiB Wasm memory, integer arithmetic and short ASCII strings. Sound is disabled. Build outputs and diagnostics live in out/. No Apple OS, ROM, private hard disk or installation key is included.

[Blood](https://github.com/anomalyco/blood) · [WABT](https://github.com/WebAssembly/wabt) · [Retro68](https://github.com/autc04/Retro68) · [Infinite Mac](https://github.com/mihaip/infinite-mac)
