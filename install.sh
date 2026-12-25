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
echo "Installing C-Menu application directories..."
echo 
echo "If you are installing to a system directory (e.g., /usr/local/bin),"
echo "you may need to run this script with sudo."
echo "Do you wish to proceed? (y/n)->"
read answer
if [ "$answer" != "y" ] && [ "$answer" != "Y" ]; then
    echo "install.sh cancelled."
    exit 1
fi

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

test=false

if [ "$#" -gt 2 ]; then
    echo "Usage: $0 [cmenu_home]"
    exit 1
fi
if [ "$#" -eq 1 ]; then
    CMENU_HOME="$1"
fi
if [ "$CMENU_HOME" == "" ]; then
    CMENU_HOME="$HOME/menuapp"
fi
CMENU_DIST="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
echo "CMENU_DIST is set to $CMENU_DIST"
echo "CMENU_HOME is set to $CMENU_HOME"
if [ -d "$CMENU_HOME" ]; then
    n=$(ls "$CMENU_HOME" | wc -l)
    if ([ "$n" -ne 0 ]); then
        echo "The directory $CMENU_HOME already exists and is not empty. What would you like to do?"
        echo
        echo " 1. Update the existing installation"
        echo " 2. Remove the existing installation and install a fresh copy"
        echo " 3. Cancel installation"
        echo
        read -p "Please select an option (1, 2, or 3): " option
        case $option in
        1)
            cmenu_path=$(cat "$CMENU_HOME"/.path 2>/dev/null)
            if [ "$cmenu_path" != "$CMENU_HOME" ]; then
                echo "Warning: The C-Menu application directory does not match $CMENU_HOME/.path"
                echo "or it was not installed by this script."
                echo "Updating may cause issues. Do you wish to proceed? (y/n)->"
                read answer
                if [ "$answer" != "y" ] && [ "$answer" != "Y" ]; then
                    echo "Update cancelled."
                    exit 1
                fi
            fi
            echo "Updating existing installation..."
            if [ "$test" == "true" ]; then
                echo "Test mode: No files will be copied."
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=0
            else
                echo "Live mode: Fles will be copied."
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=$?
            fi
            if [ "$rc" = "0" ]; then
                echo "Update completed successfully."
            else
                echo "Update failed. Please check for errors."
                exit 1
            fi
            if [ "$test" == "false" ]; then
                echo "$CMENU_HOME" >"$CMENU_HOME"/.path
            fi
            ;;
        2)
            cmenu_path=$(cat "$CMENU_HOME"/.path 2>/dev/null)
            if [ "$cmenu_path" != "$CMENU_HOME" ]; then
                echo "Warning: The C-Menu application directory does not match $CMENU_HOME/.path"
                echo "or it was not installed by this script."
                echo "Are you sure you wish to remove this directory? (y/n)->"
                read answer
                if [ "$answer" != "y" ] && [ "$answer" != "Y" ]; then
                    echo "Remove application directory cancelled."
                    exit 1
                fi
            fi
            echo "Removing existing installation..."
            if [ "$test" == "true" ]; then
                echo "Test mode: No files will be removed."
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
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
            echo "Installing fresh copy..."
            if [ "$test" == "true" ]; then
                echo "Test mode: No files will be copied."
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=0
            else
                echo "Live mode: Fles will be copied."
                if [ ! -d "$CMENU_HOME" ]; then
                    mkdir -p "$CMENU_HOME"
                    rc=$?
                fi
                if [ "$rc" != "0" ]; then
                    echo "Unable to create directory $CMENU_HOME. Please check for errors."
                    exit 1
                fi
                echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
                rc=$?
            fi
            if [ "$rc" = "0" ]; then
                echo "Installation completed successfully."
            else
                echo "Installation failed. Please check for errors."
                exit 1
            fi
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
            echo "Test mode: No files will be copied."
            echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
            rc=0
        else
            echo "Live mode: Fles will be copied."
            echo cp -Rpdu "$CMENU_DIST/menuapp/*" "$CMENU_HOME"
            rc=$?
        fi
        echo "Creating directory $CMENU_HOME"
        echo cp -Rpdu "$CMENU_DIST"/menuapp "$CMENU_HOME"
        if [ "$rc" == "0" ]; then
            echo "Installation in $CMENU_HOME completed successfully."
        else
            echo "Installation in $CMENU_HOME failed. Please check for errors."
            exit 1
        fi
        echo "$CMENU_HOME" >"$CMENU_HOME"/.path
    fi
fi
echo
echo export CMENU_HOME=$CMENU_HOME >"$CMENU_HOME"/"$SHELL".rc
echo PATH=$CMENU_HOME/bin:$PATH >>"$CMENU_HOME"/"$SHELL".rc
echo
echo "Installation completed successfully."
echo
echo "To use the application directory in $CMENU_HOME, please add"
echo
echo "source $CMENU_HOME/$SHELL.rc"
echo
echo 'to your cmenu start-up script, alias, or shell function,'
echo 'or if you want it to be your default C-Menu application'
echo 'directory, source it from your shell configuration file'
echo '(e.g., ~/.bashrc or ~/.zshrc), and restart your terminal.
