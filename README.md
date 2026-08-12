# say-windows

A lightweight command-line Text-To-Speech (TTS) utility for Windows, inspired by the native macOS `say` command. It allows you to instantly speak text directly from your Terminal, PowerShell, or Command Prompt, without keeping the shell session locked or entering an interactive mode.

## Features

- **Mac-like behavior**: Type `say your text here` and hear it instantly.
- **Multi-word support**: Dynamically joins all text arguments automatically.
- **Built-in Configuration**: Easily adjust system voices, speech rate, and volume via `say settings`.
- **Zero Dependencies**: Pure C++ utilizing the native Windows SAPI (Speech API) without bulky third-party libraries.
- **Environment Ready**: Move the compiled executable to any folder in your System PATH to use it globally from anywhere.

## Usage

Once compiled or downloaded, open your terminal and run:

### Speak text instantly
```bash
say Hello world, this is a test from my terminal
```

### Access configuration menu
```bash
say settings
```
*This menu lets you change the current Windows voice (e.g., David, Zira, or localized system voices), speech rate (-10 to 10), and volume (0 to 100).*

## Installation & Compilation

If you want to build it yourself using Visual Studio:
1. Clone this repository.
2. Open the project in Visual Studio.
3. Switch the build configuration to **Release** and your target architecture (e.g., **x64**).
4. Click **Build Solution**.
5. Copy the generated `say.exe` into your desired tools directory (e.g., `C:\tools`).
