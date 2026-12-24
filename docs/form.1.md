---
title: "form"
section: 1
header: User Manuals
footer: C-Menu Version 0.2.9
author: Bill Waller
date: June 2026
---

# NAME

form - on-screen forms

# SYNOPSIS

view [-Wk?V] [-a file_spec] [-C number] [-L number] [-T text]
[-X number] [-Y number] [-A file_spec] [-c file_spec]
[-d file_spec] [-g file_spec] [-H file_spec] [-i file_spec]
[-l text] [-o file_spec] [-R file_spec] [-S file_spec] [-Z text]
[-b text] [-e[bool]] [-f char] [-j[bool]] [-M[bool]] [-n number]
[-N[bool]] [-r[bool]] [-s[bool]] [-t number] [-u text] [-v[bool]]
[-w[bool]] [-x[bool]] [-z number] [--f_write_config]
[--minitrc=file_spec] [--parent_cmd] [--cols=number]
[--lines=number] [--title=text] [--begx=number] [--begy=number]
[--cmd_all=file_spec] [--cmd=file_spec] [--mapp_spec=file_spec]
[--log_file_spec=file_spec] [--help_spec=file_spec]
[--in_spec=file_spec] [--log_level=text] [--out_spec=file_spec]
[--receiver_cmd=file_spec] [--provider_cmd=file_spec]
[--timeout_secs=text] [--border=text] [--editor=text]
[--f_erase_remainder[=bool]] [--fill_char=char]
[--f_strip_ansi[=bool]] [--f_multiple_cmd_args[=bool]]
[--select_max=number] [--f_ln[=bool]] [--f_read_theme[=bool]]
[--f_squeeze[=bool]] [--tab_stop=number] [--brackets=text]
[--p_view_files[=bool]] [--wrap[=bool]] [--f_ignore_case[=bool]]
[--h_shift=number] [--bg=hex_clr] [--box_bg=hex_clr]
[--box_fg=hex_clr] [--brackets_bg=hex_clr] [--brackets_fg=hex_clr]
[--cmdln_bg=hex_clr] [--cmdln_fg=hex_clr] [--fg=hex_clr]
[--fill_char_bg=hex_clr] [--fill_char_fg=hex_clr]
[--ind_bg=hex_clr] [--ind_fg=hex_clr] [--ln_bg=hex_clr]
[--ln_fg=hex_clr] [--nt_bg=hex_clr] [--nt_fg=hex_clr]
[--nt_hl_bg=hex_clr] [--nt_hl_fg=hex_clr] [--nt_hl_rev_bg=hex_clr]
[--nt_hl_rev_fg=hex_clr] [--nt_rev_bg=hex_clr]
[--nt_rev_fg=hex_clr] [--ran_bg=hex_clr] [--ran_fg=hex_clr]
[--title_bg=hex_clr] [--title_fg=hex_clr] [--blue_gamma=float]
[--gray_gamma=float] [--green_gamma=float] [--red_gamma=float]
[--bblack=hex_clr] [--bblue=hex_clr] [--bcyan=hex_clr]
[--bgreen=hex_clr] [--black=hex_clr] [--blue=hex_clr]
[--bmagenta=hex_clr] [--bred=hex_clr] [--bwhite=hex_clr]
[--byellow=hex_clr] [--cyan=hex_clr] [--green=hex_clr]
[--magenta=hex_clr] [--red=hex_clr] [--white=hex_clr]
[--yellow=hex_clr] [--mapp_data=directory] [--mapp_help=directory]
[--mapp_home=directory] [--mapp_msrc=directory]
[--mapp_theme=file] [--mapp_user=directory] [--help] [--usage]
[--version] [INPUT] [OUTPUT] [HELP] [ARG4] [ARG5]

# DESCRIPTION

Use C-Menu Form when you need to enter, edit, validate, process, and submit data.

The C-Menu form command specifies a description file which defines the on-../screen
form.

# Form Description File

```bash
# ~/menuapp/msrc/iloan.f
H:Installment Loan Calculator

T:1:4:Enter any three of the four values to calculate the fourth.
T:2:4:Only one field can be left blank or zero.
T:3:4:Press F5 to calculate the missing value.

T:5:14:Principal Amount:
F:5:33:14:Currency

T:6:14:Number of Months:
F:6:33:5:Decimal_Int

T:7:10:Annual Interest Rate:
F:7:33:5:APR

T:8:16:Payment Amount:
F:8:33:12:Currency

T:10:1:First Payment Date (Yyyymmdd):
F:10:33:10:Yyyymmdd

G
?iloan.hlp
```

# Text

Specification:

```bash
T:line:column:text
```

Example:

```bash
T:5:14:Principal Amount
```

Parameter 1 - "T" designates line type as text

Character 2 - ":" separator used to parse the remainder of the line

Parameter 2 - "5" form window line

Parameter 3 - "14" form window column

Parameter 4 - "Principal Amount" text to display in form window


# Fields

Specification:

```bash
F:line:column:length:data_type
```

Example:

```bash
F:5:33:14:Currency
```

Parameter 1 - "F" designates line type as field

Character 2 - ":" separator used to parse the remainder of the line

Parameter 2 - "5" form window line

Parameter 3 - "33" form window column

Parameter 4 - "14" field length

Parameter 5 - "Currency" data type

# Directives

Specification:

```bash
(C|G|Q)
```

"C" - specifies that the field is a calculated field, which means its value will be calculated by an external executable specified with the -S option in the form command line.

"G" - specifies that the field values are to be received from an external
program specified with the -S option.

"Q" - specifies that field values are to be provided by an external executable
specified with the -S option and parameterized with a key value for a query
operation.

# Form Data Types

String
Left justified with trailing spaces ignored. Note: pressing the space bar
with the cursor on the first position of a field will delete the first character
and shift the field left one character position.

Decimal Integer
composed of digits 0-9, with an optional leading minus sign for negative numbers. Right justified with leading zeros ignored.

Hexadecimal Integer
composed of digits 0-9 and letters A-F, with an optional leading minus sign for negative numbers. Right justified with leading zeros ignored.

Float
composed of digits 0-9, with an optional leading minus sign for negative numbers, and an optional decimal point. Right justified with leading zeros ignored.

Double
composed of digits 0-9, with an optional leading minus sign for negative numbers, and an optional decimal point. Right justified with leading zeros ignored.

Currency
composed of digits 0-9, with an optional leading minus sign for negative numbers, and an optional decimal point. Right justified with leading zeros ignored. When displayed, currency values are formatted with digit group separators and two decimal places.

Yyyymmdd
composed of digits 0-9. When displayed, date values are formatted as
YYYY-MM-DD. Invalid dates will be rejected.

Hhmmss
composed of digits 0-9. When displayed, time values are formatted as
HH:MM:SS. Invalid times will be rejected.

APR
composed of digits 0-9, with an optional decimal point and minus sign. When displayed, APR values are formatted with an optional leading minus sign, up to three digits to the left of the decimal point, and up to four digits to the right of the decimal point, followed by a percent sign. For example: -12.3456.

# Examples

# Installment Loan Calculations

Specification:

```bash
!form -d description_file  \
    [ -i input_file ] &| [ -S executable_provider ] &
    [ -o output_file ] &| [ -R executable_receiver ]
```

Example:

```bash
:     Installment Loan Calculations
!form iloan.f -i iloan.dat -S iloan -R "view -S \"amort %%\"" -o iloan.dat
```

The argument specified with option "-d" is the form description file. If no "-d"
option is specified, Form will attach the first non-option argument as its description file.

The form description file, "iloan.f", defines text and fields and their data types. See the Form Description File section above for details on how to define text and fields in the form description file.

The argument specified with option "-i" is the input file from which Form will
read initial field values. If no "-i" option is specified, Form will attach the second non-option argument as its input file.

-S iloan: specifies that the executable "iloan" will be run as a provider (source) of input to the form. Because iloan.f contains a line with the "G", getter directive, Form will display the form populated from the input file, "iloan.dat".

The first "-S" in the above example belongs to Form, and the second "-S" belongs
to View. The first "-S" directs Form to execute "iloan" and read form data from its standard output.

The "-R" option specifies a receiver executable, "view -S \"amort %%\""

The second "-S" belongs to View and directs it to execute "amort %%", substituting "%%" with the form data, and read the resulting data from its standard output to display in the View window.

The user can edit the form data and press F10 Accept or F9 Cancel.

If the user presses F10 Accept, Form will execute "iloan" with form data as arguments. "iloan" will process the form data and write the resulting data to standard output. Form reads the resulting data from a pipe and displays the updated form data.

If a "-o" option was specified on the form command line, and the user presses F10 Accept again, the updated data will be written to the output file specified. The user may alternatively press F5 to go back into edit mode.

After iloan calculates new values for the form, the user may press F10 a second
time and Form will dispatch View with the data fields from the form.

iloan and amort are trivial applications to demonstrate how to use external executables
with C-Menu Form. For the purpose of demonstration, we shall designate the images above as 1) upper left, 2) upper right, 3) lower left, and 4) lower right.

Notice in window 4), I have set the field brackets in the configuration
file, ~/menuapp/.minitrc. The brackets tend to look good so long as you don't over-crowd the form with 10 or 15 fields on some lines.

**_Chyron_**

Also notice the chyron, the line at the bottom of the form window. It is
used to convey state information to the user and to present the user with a set
of relevant commands. In the Form windows 2) and 3) above, the chyron highlights
the most likely next steps for the user, which are F5 Process and F5 Edit
respectively. The user can select commands with the keys indicated or by
clicking the command with the mouse. For example, if the user clicks "INS" in
the chyron or presses the insert key, the field mode changes from overwrite to
insert and the "INS" in the chyron will be highlighted to indicate the current
field mode. Press insert or click "INS" again to toggle back to overwrite mode.

Here's the workflow for the Installment Loan Calculations menu item:

- The user selects the "Installment Loan Calculations" menu item, which executes the form command with the specified description file, iloan.f. Form opens the input file, iloan.dat, reads field data, and displays ../screen 1) it in the Form window. The user edits the data, changing the Principal Amount to $100,000. The user tabs down to the Payment Amount field and presses enter which erases the field above and to the right of the cursor. (this behavior is controlled by the setting --erase_remainder which is generally set in ~/menuapp/.minitrc) This sets the Payment Amount to zero. When finished editing, the user presses F10 Accept.

- Form displays Screen 2). Because a C, G, or Q directive is specified in the form description file, the chyron (the text line across the bottom of the form window) presents the user with a new set of commands, one of which is F5 Process. The user presses F5 Process, which executes the iloan executable with the form data as arguments.

- If any three of the data values are present and valid, iloan will calculate any remaining value which is set to zero and write the resulting data to standard output. Form displays Screen 3) with the resulting data. If the user enters all four values, iloan will simply output the data as received from Form without performing any calculations. The user can return to edit mode by pressing F5 Edit or F10 Accept to save the data to the specified output-file, iloan.dat.

- The user can experiment with the numbers in the form, running as many
  calculation cycles as necessary. When the user gets the desired results, and presses
  the F10 key, the following ../screen appears in View.

# Cash Receipts

**_Cash Receipts_** also works like Installment Loan Calculations, except no external
executable is specified to process data. Obviously, this menu item is not very
useful as it stands. It is included here as a challenge in some industrious
developer who can write external executables or scripts to provide database interaction and ancillary menu items to track deposit slips and batch numbers and post to general ledger.

```bash
:     Cash Receipts
!form receipt.f -i receipt.dat -o receipt.dat
```

The left hand Form window demonstrates the use of fill characters to signify allocated, but unpopulated field space. This is a setting that can be specified on the command line or in the C-Menu configuration file, ~/.minitrc.

Usage Examples:

```bash
# .minitrc
fill_character=_
fill_character=.
```

The right hand ../screen above demonstrates the use of brackets to enclose the
space for entering field data. This is also a setting that can be specified on the command line or in the C-Menu configuration file, ~/.minitrc.

```bash
# .minitrc
brackets=[]
brackets={}
```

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
