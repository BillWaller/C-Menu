#!/usr/bin/env bash
#   install.sh
#   C-Menu - A User Interface Toolkit
#   Copyright © Bill Waller 2025, 2026
#   MIT License
#   billxwaller@gmail.com
#   7t5x0xbwlf
#
# This script will install or update C-Menu application directories on a Linux
# system.
#
# WARNING: This script is pre-release software and is provided as-is.
# It has been tested, but it may still contain bugs or other issues that could
# cause problems on your system. Use at your own risk.
#
# Currently, this script runs in test mode by default. If you wish to run it in
# live mode, you can comment out "test=true" at line 22.
#
# if [ "$EUID" -ne 0 ]; then
#   echo "Please run as root"
#   exit
# fi

false=0
true=1
mkbak() {
    while [ "1" ]; do
        ((d = d + 1))
        try="$1.$d"
        if [ ! -d "$try" ]; then
            bak=$try
            return $true
        fi
        if [ "$d" == "4" ]; then
            return $false
        fi
    done
}
test=true
echo "This is a pre-release version of the C-Menu application directory installer."
echo "It currently runs in test mode by default, which means that no files will"
echo "be copied or deleted, but it will show the commands that would be executed"
echo "if it were live."
echo
echo "If you wish to run this script in live mode, enter "'"'live'"'" at the prompt."
# echo
# echo "If you wish to run this script in test mode, enter "'"'test'"'" at the
# prompt."
echo
read -p "Do you wish to proceed? (y/n)->" answer
if [ "$answer" == "live" ]; then
    test=false
    echo "Running in live mode."
else
    if [ "$answer" != "y" ] && [ "$answer" != "Y" ]; then
        echo "install.sh cancelled."
        exit 1
    fi
fi
echo
if [ "$#" -gt 2 ]; then
    echo "Usage: $0 [cmenu_home]"
    exit 1
else
    if [ "$#" -gt 1 ]; then
        if [ "$1" == "test" ]; then
            test=true
            CMENU_HOME="$2"
        else
            if [ "$2" == "test" ]; then
                test=true
                CMENU_HOME="$1"
            else
                echo "Usage: $0 [cmenu_home][test]"
                exit 1
            fi
        fi
    else
        if [ "$#" -eq 1 ]; then
            CMENU_HOME="$1"
        else
            if [ "$CMENU_HOME" != "" ]; then
                echo "Using CMENU_HOME=$CMENU_HOME set in current environment"
            else
                CMENU_HOME="$HOME/menuapp"
                echo "Using CMENU_HOME=$CMENU_HOME" '(default)'
            fi
        fi
    fi
fi
if [ "$CMENU_HOME" == "" ]; then
    echo "CMENU_HOME is not set. Please set it to the desired installation directory,"
    echo "or specify it as an argument to this script."
    echo "Usage: $0 [cmenu_home]"
    exit 1
else
    if [ ! -d "$CMENU_HOME" ]; then
        if [ "$test" == "true" ]; then
            echo test: mkdir -p "$CMENU_HOME"
            rc=0
            test_directory=true
            n=0
            if [ "$rc" != "0" ]; then
                echo "Unable to create directory $CMENU_HOME. Please check for errors."
                exit 1
            fi
        else
            echo mkdir -p "$CMENU_HOME"
            mkdir -p "$CMENU_HOME"
            rc=$?
            if [ "$rc" != "0" ]; then
                echo "Unable to create directory $CMENU_HOME. Please check for errors."
                exit 1
            fi
        fi
    fi
fi
echo
if [ "$test" == "true" ]; then
    echo "Running in test mode."
else
    echo "Running in live mode."
fi
echo
CMENU_DIST="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ ! -d "$CMENU_DIST/menuapp" ]; then
    echo "$CMENU_DIST/menuapp No such directory"
    exit 1
fi
echo "CMENU_DIST is set to $CMENU_DIST"
echo "CMENU_HOME is set to $CMENU_HOME"
if [ -d "$CMENU_HOME" ] || [ "$test_directory" ]; then
    if [ "$test_directory" != "true" ]; then
        n=$(ls $CMENU_HOME | wc -l)
    fi
    if ([ $n -ne 0 ]); then
        echo
        echo "The directory $CMENU_HOME already exists and is not empty. What would you like to do?"
        echo
        echo " 1. Update the existing installation"
        echo " 2. Remove the existing installation and install a fresh copy"
        echo " 3. Cancel installation"
        echo
        read -p "Please select an option (1, 2, or 3): " option
        case $option in
        1)
            #           Verify that the existing installation was installed by
            #           this script and matches the current CMENU_HOME
            if [ -f "$CMENU_HOME"/.path ]; then
                cmenu_path=$(cat "$CMENU_HOME"/.path 2>/dev/null)
                if [ "$cmenu_path" != "$CMENU_HOME" ]; then
                    echo "Warning: $CMENU_HOME/.path contains $cmenu_path,"
                    echo "which does not match the current CMENU_HOME, $CMENU_HOME."
                    echo "Either it is not in its original location, echo or"
                    echo "it was not installed by this script."
                    echo "Updating will overwrite the contents of $CMENU_HOME"
                    echo
                    read -p "Do you wish to proceed? (y/n->)" answer
                    if [ "$answer" != "y" ] && [ "$answer" != "Y" ]; then
                        echo "install.sh cancelled"
                        exit 1
                    fi
                fi
            fi
            echo "Updating existing installation..."
            if [ "$test" == "true" ]; then
                echo test cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=0
            else
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=$?
            fi
            if [ "$rc" = "0" ]; then
                echo "Update completed successfully."
            else
                echo "Update failed. Please check for errors."
                exit 1
            fi
            if [ "$test" == "true" ]; then
                echo "echo $CMENU_HOME" '>' "$CMENU_HOME/.path"
            else
                # store installation path in a hidden file for future reference
                echo "$CMENU_HOME" >"$CMENU_HOME"/.path
            fi
            ;;
        2)
            #           Verify that the existing installation was installed by this script
            #           and matches the current CMENU_HOME
            cmenu_path=$(cat "$CMENU_HOME"/.path 2>/dev/null)
            if [ "$cmenu_path" != "$CMENU_HOME" ]; then
                echo "Warning: The C-Menu application directory, $CMENU_HOME, >" answer
                echo 'does not match $CMENU_HOME/.path, ' "$cmenu_path"
                echo "or it was not installed by this script."
                echo
                read -p "Are you sure you wish to remove this directory? (y/n)->" answer
                if [ "$answer" != "y" ] && [ "$answer" != "Y" ]; then
                    echo "Remove application directory cancelled."
                    exit 1
                fi
            fi
            if [ "$test" == "true" ]; then
                echo test rm -rf "$CMENU_HOME"
                rc=0
            else
                echo "Live mode: Fles will be deleted."
                echo rm -rf "$CMENU_HOME"
                rc=$?
            fi
            if [ "$?" = "0" ]; then
                echo "Removed $CMENU_HOME."
            else
                echo "Unable to remove $CMENU_HOME. Please check for errors."
                exit 1
            fi
            if [ "$test" == "true" ]; then
                echo test cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=0
            else
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=$?
            fi
            #           Store the installation path in a hidden file for future reference
            echo "$CMENU_HOME" >"$CMENU_HOME"/.path
            ;;
        3)
            echo "Installation cancelled."
            exit 0
            ;;
        *)
            echo "Invalid option. Installation cancelled."
            exit 1
            ;;
        esac
    else
        if [ "$test" == "true" ]; then
            echo test mkdir -p "$CMENU_HOME"
            echo test cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
            rc=0
        else
            echo mkdir -p "$CMENU_HOME"
            mkdir -p "$CMENU_HOME"
            rc=$?
            if [ "$rc" != "0" ]; then
                echo "Unable to create directory $CMENU_HOME. Please check for errors."
                exit 1
            fi
            if [ ! -d "$CMENU_DIST"/menuapp ]; then
                echo "$CMENU_DIST/menuapp No such directory"
                exit 1
            fi
            echo cp -Rpdu "$CMENU_DIST/menuapp/* $CMENU_HOME"
            cp -Rpdu "$CMENU_DIST"/menuapp/* "$CMENU_HOME" >/dev/null
            rc=$?
        fi
        #       Store the installation path in a hidden file for future
        #       reference
        if [ "$test" == "true" ]; then
            echo '$CMENU_HOME" >$CMENU_HOME/.path'
        else
            echo "$CMENU_HOME" >"$CMENU_HOME"/.path
        fi
    fi
fi
if [ ! -d "$CMENU_HOME" ] && [ $test_directory != true ]; then
    echo "Installation failed. $CMENU_HOME does not exist."
    exit 1
fi
if [ "$rc" -ne "0" ]; then
    echo "Installation failed. Please check for errors."
    exit 1
fi
echo
if [ $test_directory ]; then
    echo 'export CMENU_HOME=$CMENU_HOME >"$CMENU_HOME"/"$SHELL".rc'
    echo 'PATH=$CMENU_HOME/bin:$PATH >"$CMENU_HOME"/"$SHELL".rc'
else
    echo export CMENU_HOME=$CMENU_HOME >"$CMENU_HOME"/"$SHELL".rc
    echo PATH=$CMENU_HOME/bin:$PATH >>"$CMENU_HOME"/"$SHELL".rc
fi
if [ "$rc" == "0" ]; then
    echo
    echo "Installation in $CMENU_HOME completed successfully."
else
    echo
    echo "Installation in $CMENU_HOME failed. Please check for errors."
    exit 1
fi
echo
echo "To use the application directory in $CMENU_HOME, please add"
echo
echo "source $CMENU_HOME/$SHELL.rc"
echo
echo 'to your cmenu start-up script, alias, or shell function,'
echo 'or if you want it to be your default C-Menu application'
echo 'directory, source it from your shell configuration file'
echo '(e.g., ~/.bashrc or ~/.zshrc), and restart your terminal.'
