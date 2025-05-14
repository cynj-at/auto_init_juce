## Instruction for setting up vscode-juce-plugin

- this instruction is for macOS only! For other systems, you have to make some changes to ```launch.json``` and tasks.json in the Template folder
- be sure to have REAPER installed or change your DAW executable path in the ```launch.json```
- copy the template files into your desired folder
- change all the {yourFolder} in the following function to your desired folder
- also change the ```{yourGit-Juce}``` to the desired juce on git (e.g. ```git submodule add https://github.com/{your-name}/juce.git juce```)
- if you use vscode instead of vscodium please change the line ```codium .``` to ```code .```
- add this function to your ```~/.zshrc```: 
```
 function init_juce() {
  if [ -z "$1" ]; then
    echo "❗ Please type a plugin name: init_juce myPlugin"
    return 1
  fi

  local name=$1
  local target="./$name"

  mkdir -p "$target/src"
  cp {yourFolder}/Templates/PluginProcessor.* "$target/src/"
  cp {yourFolder}/Templates/PluginEditor.* "$target/src/"
  cp {yourFolder}/Templates/CMakeLists.txt "$target/CMakeLists.txt"
  mkdir -p "$target/.vscode"
  cp {yourFolder}/Templates/.vscode/* "$target/.vscode/"

  cd "$target"
  git init
  git submodule add {yourGit-Juce} juce

  echo "✅ Project '$name' was created successfully."

  codium .
}
```
- after that, type ```source ~/.zshrc``` to make the function available
- then you can go to your location where you want to initialize a new project
- type ```init_juce {desiredName}``` and it will start to setup
- if nothing went wrong, vscodium (or vscode) should start automatically in the project folder
- change the ```set(PLUGIN_NAME {yourDesiredName})``` to your plugin name
- you need a c++ debugger in vscodium (vscode)
- for macOS it is the CodeLLDB extension
- when everything is set, you can go into the debug in your vscodium (vscode) and launch it
- you can either choose 'Launch Reaper' or 'Launch Standalone Plugin'
- if you choose the Standalone:
  + you have to give vscodium/vscode the Developer Tools rights
  + if it doesn't pop-up when you launch, you have to go to ```settings->Privacy & Security->Developer Tools->add vscodium/vscode with the small +```
  + it might be that you have to restart your system
  + you also have to change ```{myPlugin} launch.json``` file to the same name as you named your plugin in the ```CMakeLists.txt```:
  ```
    {
      "name": "Launch Standalone Plugin",
      "type": "lldb",
      "request": "launch",
      "program": "${workspaceFolder}/build/bin/Standalone/{myPlugin}.app/Contents/MacOS/{myPlugin}",
      "cwd": "${workspaceFolder}",
      "stopAtEntry": false,
      "preLaunchTask": "Build Plugin"
    }
  ```
  + the same you have to change in the tasks.json:
  ```
    {
      "label": "Launch Standalone Plugin",
      "type": "shell",
      "command": "${workspaceFolder}/build/bin/Standalone/{myPlugin}.app/Contents/MacOS/{myPlugin}",
      "dependsOn": ["Build Plugin"],
      "group": {
        "kind": "test",
        "isDefault": true
    }
  ```
- then you're good to go with either Standalone or Reaper
- the first time it builds, it could take a while because it creates a new ```JuceHeader.h``` file which is needed
- your own source files and other adjustments you have to do by yourself in the ```CMakeLists.txt```