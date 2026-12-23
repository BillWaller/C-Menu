#!/usr/bin/env bash
# This script is used to install the C-Menu example application on a Linux 
# system.
# if [ "$EUID" -ne 0 ]; then
#   echo "Please run as root"
#   exit
# fi

if [ "$#" -gt 1 ]; then
    echo "Usage: $0"
    exit 1
fi
CMENU_SRC="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
echo "CMENU_SRC is set to $CMENU_SRC"
if [ "$CMENU_HOME" == "" ]; then
    if [ "$#" -eq 0 ]; then
        echo "The CMENU_HOME environment variable must be set to run this script."
        echo
        echo "Please set the CMENU_HOME environment variable in your"
        echo ".bashrc or .zshrc file, and source the file.
        echo
        echo "For example:"
        echo
        echo "    export CMENU_HOME=~/menuapp >> ~/.bashrc"
        echo 
        echo "Then source the file."
        echo 
        echo "    source ~/.bashrc"
        echo
        echo "When you are finished, run $0 again."
        exit 0
    fi
fi
echo "CMENU_HOME is set to $CMENU_HOME"
if [ -d "$CMENU_HOME" ]; then
    echo "The directory $CMENU_HOME already exists. What would you like to do?"
    echo
    echo " 1. Update the existing installation"
    echo " 2. Remove the existing installation and install a fresh copy"
    echo " 3. Cancel installation"
    echo
    read -p "Please select an option (1, 2, or 3): " option
    case $option in
        1)
            echo "Updating existing installation..."
            cp -Rpdu "$CMENU_SRC/menuapp/*" "$CMENU_HOME"
            if [ "$?" = "0" ]; then
                echo "Update completed successfully."
            else
                echo "Update failed. Please check for errors."
                exit 1
            fi
            ;;
        2)
            echo "Removing existing installation..."
            rm -rf "$CMENU_HOME"
            if [ "$?" = "0" ]; then
                echo "Removed $CMENU_HOME."
            else
                echo "Unable to remove $CMENU_HOME. Please check for errors."
                exit 1
            fi
            echo "Installing fresh copy..."

            cp -Rpdu "$CMENU_SRC/menuapp" "$CMENU_HOME"
            if [ "$?" = "0" ]; then
                echo "Installation completed successfully."
            else
                echo "Installation failed. Please check for errors."
                exit 1
            fi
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
    echo "The directory $CMENU_HOME does not exist. Would you like  for me to create it? (y/n)->"
    read answer
    if [ "$answer" == "y" ]; then
        mkdir -p "$CMENU_HOME"
        echo "Created directory $CMENU_HOME"
    else
        echo "Please set the CMENU_HOME environment variable to an existing directory."
        exit 1
    fi
fi



