#!/usr/bin/env bash

# This script is used to build the project using CMake with different UI options.

if [ ! -d build ]; then
    mkdir -p build
fi
cd build

# To build C-Menu with the NCurses library:
# echo "cmake .. -D UI=NCURSES_UI">UI.cmk

# To build C-Menu with the Notcurses library
# echo "cmake .. -D UI=NOTCURSES_UI">UI.cmk

if [ "../Prefix.mk" == "" ] || [ ! -f "../Prefix.mk" ]; then
    echo "Please specify the Prefix option in Prefix.mk"
    echo "example: PREFIX=$HOME/menuapp"
    exit 1
fi
. ../Prefix.mk
. ../UI.cmk
echo cmake .. -D CMAKE_INSTALL_PREFIX="$PREFIX" $UI -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
exit 0
cmake .. -D CMAKE_INSTALL_PREFIX="$PREFIX" $UI -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
# compile_commands.json is needed for clangd to work properly
cp compile_commands.json ..
UI="$(sed 's/^.*=//' ../UI.cmk)"
# copy compile_commands.json to ncurses or notcurses version to
# facilitate chkui -s / chkbuild -s
if [ "$UI" == "NCURSES_UI" ]; then
    cp compile_commands.json ../compile_commands_ncurses.json
else
    cp compile_commands.json ../compile_commands_notcurses.json
fi
# make
# make install
