## Instruction for setting up vscode-juce-plugin

- clone this repo somewhere permanent, then make the `ij` script available as a command (add its directory to your `PATH`, or create an alias/symlink to it)
- go to the location where you want to create a new project, then run:
  - `ij init {myPlugin} {optional custom JUCE repo URL}` — auto-detects macOS, Linux, or Windows (Git Bash) and picks the right flow
  - `ij init_arch {myPlugin}` — force the Linux/Arch flow (Ninja, gdb, pkg-config GTK/WebKit/ALSA/CURL detection)
  - `ij init_juce {myPlugin}` — force the macOS flow (Unix Makefiles, lldb)
  - `ij init_windows {myPlugin}` — force the Windows flow (Visual Studio generator, cppvsdbg)
- the plugin name must start with a letter and contain only letters, digits, and underscores (it's used as both a C++ class name fragment and a directory name)
- if nothing went wrong, VS Code should start automatically in the new project folder
- the first build takes a while because it generates `JuceHeader.h`
- your own source files and further CMake adjustments are up to you in `CMakeLists.txt`

### macOS

- requires the CodeLLDB extension for debugging
- be sure to have REAPER installed, or change the DAW executable path in `.vscode/launch.json`
- if you choose the Standalone debug target:
  + VS Code needs Developer Tools permission
  + if the permission prompt doesn't pop up when you launch, go to `System Settings -> Privacy & Security -> Developer Tools` and add VS Code with the `+` button
  + you may need to restart your system for this to take effect
- in the Run and Debug panel, choose either "Launch Reaper" or "Launch Standalone Plugin"

### Linux / Arch

- requires the C/C++ extension (for `cppdbg` + gdb)
- the generated project uses Ninja and links Linux GUI dependencies (GTK3, WebKit2GTK, CURL, ALSA) via `cmake/FindLinuxDependencies.cmake`, which needs `pkg-config` and those dev packages installed on your system
- the "Build Plugin" task also copies the built VST3 to `~/.vst3/`
- in the Run and Debug panel, choose "Debug Standalone Plugin", "Debug VST3 in Host (Attach)", or "Launch Reaper (Linux)"

### Windows

- requires:
  - Git for Windows (provides Git Bash — `ij` is a bash script and needs it to run at all)
  - Visual Studio 2022 Build Tools (or full Visual Studio) with the "Desktop development with C++" workload, and CMake on `PATH`
  - the VS Code C/C++ extension (`ms-vscode.cpptools`), for `cppvsdbg` debugging
- run `ij init_windows myPlugin` from a Git Bash prompt
- the generated project defaults to the `"Visual Studio 17 2022"` CMake generator; if you only have VS 2019 installed, edit the generator string in `.vscode/tasks.json` and `.vscode/settings.json` to `"Visual Studio 16 2019"`
- the built VST3 is placed wherever JUCE's `COPY_PLUGIN_AFTER_BUILD` puts it by default (typically your per-user or system VST3 folder) — if your DAW doesn't pick it up automatically, check the actual `build/**` output tree and add that folder to your DAW's VST3 scan paths
- in the Run and Debug panel, choose "Debug Standalone Plugin", "Debug VST3 in Host (Attach)", or "Launch Reaper (Windows)"
- this flow hasn't been verified on a real Windows machine yet — if the debug launch path (`build/bin/Standalone/{myPlugin}.exe`) doesn't match your actual build output, adjust the paths in `.vscode/launch.json` and `.vscode/tasks.json`
