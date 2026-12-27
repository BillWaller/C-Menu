---
title: "whence"
section: 1
header: User Manuals
footer: C-Menu Version 0.2.9
author: Bill Waller
date: June 2026
---

# NAME

whence

# SYNOPSIS

whence [-asvx?V] [-p text] [--all] [--path=text] [--setuid] [--verbose]
            [--executable] [--help] [--usage] [--version] 

# DESCRIPTION

report occurrences of the specified file in the directories listed in the specified path string. If no path string is specified, whence uses the PATH environment variable.

default path strings: PATH environment variable

returns number of matches found


# OPTIONS


-a --all
    lists all occurrences of the specified file

-p --path
    uses the specified path string instead of the PATH environment variable

-s --setuid
    lists only occurrences of the specified file that have the setuid bit set

-v --verbose
    prints verbose messages about the search process

-x --executable
    lists only occurrences of the specified file that are executable

-? --help
    prints a short usage message

Mandatory or optional arguments to long options are also mandatory or optional
for any corresponding short options.

# OUTPUT

If successful, whence prints the list of matching files to standard output and returns the number of matching files. If unsuccessful, whence returns 0.

# THE NAME

Because nobody says "whence is this file located?" anymore.

# EXAMPLES


* to report C-Menu missing and duplicate executables

```bash
#!/usr/bin/env bash
# chkinst
# check cmenu installation for missing and duplicate executables

chkexe() {
    whence -a $1
}
perror() {
    echo $red$1$reset
}
red='[0;31m'
green='[0;32m'
reset='[0m'
IFS="
"
for file in $(echo "form
lf
menu
pick
view
rsh
rsh_static
rsh_pam
stripansi
whence"); do
    chkexe $file >/dev/null 2>&1
    rc="$?"
    if [ "$rc" = 0 ]; then
        perror "$file not found"
    fi
    if [ "$rc" -gt "1" ]; then
        perror "$file duplicates found"
        whence -a $file | sed 's/^/    /'
    fi
    if [ "$rc" = 1 ]; then
        echo $file ok
    fi
done
```

* to report C-Menu missing and duplicate libraries from /etc/ld.so.conf

```bash
#!/usr/bin/env bash
# chklibs
# check for missing and duplicate libraries
perror() {
    echo $red$1$reset
}
red='[0;31m'
green='[0;32m'
reset='[0m'
if [ "$#" -ne 1 ]; then
    echo "Usage: $0 \<library file name\>"
    exit 1
fi
lib=$1
for dir in $(ldconfig -v -N -X 2>/dev/null | grep ^/. | sed 's/:.*$//'); do
    if [ "$path" = "" ]; then
        path=$dir
    else
        path=$path:$dir
    fi
done
whence -p $path -a $lib >/dev/null 2>&1
rc="$?"
if [ "$rc" = 0 ]; then
    perror "$lib not found"
fi
if [ "$rc" -gt "1" ]; then
    perror "$lib duplicates found"
    whence -p $path -a $lib | sed 's/^/    /'
fi
if [ "$rc" = 1 ]; then
    whence -p $path -a $lib
fi
```

```bash
chklibs libcm.so
```

```bash
libcm.so duplicates found
    /home/bill/menuapp/lib64/libcm.so
    /lib64/libcm.so
```


# REPORTING BUGS

Report bugs to <billxwaller@gmail.com>.

# COPYRIGHT

Copyright © 2026 Bill Waller.

# LICENSE

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to use,
copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the
Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

# SEE ALSO

C-Menu Menu, Form, Pick, View, RSH, C-Keys

```
C-Menu - A User Interface Toolkit
Copyright © Bill Waller 2025, 2026
MIT License
billxwaller@gmail.com
7t5x0xbwlf
```
