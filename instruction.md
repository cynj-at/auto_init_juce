## Instruction for setting up vscode-juce-plugin

- this instruction is for macOS only! For other systems, you have to make some changes to ```launch.json``` and tasks.json in the Template folder
- be sure to have REAPER installed or change your DAW executable path in the ```launch.json```
- you can choose a custom juce-version as the second argument (```init_juce {myPlugin} "{custom juce link from github}"```)
- if you use vscode instead of vscodium please change the line ```codium .``` to ```code .```
- to make it work, clone into the repo and create an alias to the ij file in your bash or zsh config (```~/.zshrh```)
- after that, type ```source ~/.zshrc``` to make it available
- then you can go to your location where you want to initialize a new project
- type ```{your alias name} init {myPlugin} {custom juce link from github}``` and it will start to setup
- if nothing went wrong, vscodium (or vscode) should start automatically in the project folder
- you need a c++ debugger in vscodium (vscode)
- for macOS it is the CodeLLDB extension
- when everything is set, you can go into the debug in your vscodium (vscode) and launch it
- you can either choose 'Launch Reaper' or 'Launch Standalone Plugin'
- if you choose the Standalone:
  + you have to give vscodium/vscode the Developer Tools rights
  + if it doesn't pop-up when you launch, you have to go to ```settings->Privacy & Security->Developer Tools->add vscodium/vscode with the small +```
  + it might be that you have to restart your system
- then you're good to go with either Standalone or Reaper
- the first time it builds, it could take a while because it creates a new ```JuceHeader.h``` file which is needed
- your own source files and other adjustments you have to do by yourself in the ```CMakeLists.txt```