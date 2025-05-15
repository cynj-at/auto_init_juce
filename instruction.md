## Instruction for setting up vscode-juce-plugin

- this instruction is for macOS only! For other systems, you have to make some changes to ```launch.json``` and tasks.json in the Template folder
- be sure to have REAPER installed or change your DAW executable path in the ```launch.json```
- you can choose a custom juce-version as the second argument (```init_juce {myPlugin} "{custom juce link from github}"```)
- if you use vscode instead of vscodium please change the line ```codium .``` to ```code .```
- add this function to your ```~/.zshrc```: 
```
 function init_juce()
{
  if [ -z "$1" ]; then
    echo "❗ Please type a plugin name: init_juce myPlugin"
    return 1
  fi

  # check for second argument and set custom_juce_repo
  if [ -n "$2" ]; then
        local juce_repo=$2
        echo "Using custom JUCE repo: $juce_repo"
  else
        local juce_repo="https://github.com/juce-framework/JUCE"
  fi

  local name=$1
  local target="./$name"
  local root="$(pwd)"

  local template_dir="juce_temp_data_dir__"
  git clone https://github.com/cynj-at/auto_init_juce "${template_dir}"

  mkdir -p "$target/src"
  cp ${template_dir}/Templates/PluginProcessor.* "$target/src/"
  cp ${template_dir}/Templates/PluginEditor.* "$target/src/"
  cp ${template_dir}/Templates/CMakeLists.txt "$target/CMakeLists.txt"
  mkdir -p "$target/.vscode"
  cp ${template_dir}/Templates/.vscode/* "$target/.vscode/"

  cd "$target"

  # replace all occurences of {myPlugin} in all files in .vscode and src
  find . -type f -exec sed -i '' "s/{myPlugin}/$name/g" {} \;

  git init
  git submodule add "${juce_repo}" juce
  rm -rf ${template_dir}
  echo "✅ Project '$name' was created successfully."

  codium .
}
```
- after that, type ```source ~/.zshrc``` to make the function available
- then you can go to your location where you want to initialize a new project
- type ```init_juce {myPlugin} {custom juce link from github}``` and it will start to setup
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