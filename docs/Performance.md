![C-Menu Performance](../screenshots/Performance.png)

**_NEW_** C-Menu Installation Guide

[C-Menu User Guide](C-Menu-UG.md)

[C-Menu Installation Guide](INSTALL.md)

# Design Philosophy and Optimizations

To build truly outstanding applications with C-Menu, it is essential to understand the design philosophy and optimizations that C-Menu provides and how to leverage them.

C-Menu was not meant to replace GUI or shell-based applications, but to compliment them by providing an alternative to users who demand the performance and efficiency possible with terminal-based interfaces. C-Menu's design philosophy is centered around simplicity, efficiency, and directness.

C-Menu provides a powerful set of internal functions that allow you to create complex and responsive applications while minimizing the need for external executables or shells. By using C-Menu's internal functions and direct execution capabilities, you can achieve performance levels that are orders of magnitude beyond than traditional shell and GUI based menu systems.

Hard-core, veteran programmers tend to prefer the black screen terminal over flashy GUIs for good reason. It's not just a matter of aesthetics, but a reflection of the underlying design philosophy and optimizations that terminal-based applications can provide. Terminal applications have a more direct and efficient interface to the underlying operating system, resulting in exceptional performance and greater control over resources.

Understandably, less experienced users prefer a GUI interface because a raw terminal interface, while powerful, can be terse and unforgiving. Becoming truly proficient with the terminal environment requires a significant investment of time and effort. In contrast, GUI interfaces are generally more intuitive and user-friendly, especially for those who are not familiar with the Unix command-line. A GUI provides visual cues and interactive elements that can make it easier for users to navigate and perform tasks without needing to remember complex commands or syntax.

C-Menu's design objective is to provide the best of both worlds by combining the speed and efficiency of terminal-based applications with an attractive, intuitive, and user-friendly framework. C-Menu's internal functions and direct execution capabilities allow you to create applications that are fast and responsive, while its menu system provides a more accessible, intuitive, and visually appealing interface.

With the C-Menu applications you create, intelligent users will discover a new sense of freedom, unbridled by slugish response times that wreck continuity of thought.

# lf4 test - using find and fd for baseline comparison

## Performance Comparison - File Finders

A file finder is one of the most often used utilities, so it's speed and
efficiency can make a significant difference in the overall performance of an application, especially if it is called repetitively. 

The following is a performance comparison of three file finders: `find`, `fd`, and `lf`. The test was conducted on a directory containing 517,821 files. The elapsed time for each file finder to complete the search is recorded below.

find /home/bill
0.37user 0.48system 0:00.86elapsed 99%CPU (0avgtext+0avgdata 35076maxresident)k
0inputs+105400outputs (0major+12106minor)pagefaults 0swaps
find found 517821 files


fd . -H -I /home/bill
0.69user 0.61system 0:00.15elapsed 874%CPU (0avgtext+0avgdata 159452maxresident)k
0inputs+105464outputs (0major+4233minor)pagefaults 0swaps
fd found 517821 files


lf -H -T7 /home/bill
0.15user 0.34system 0:00.08elapsed 607%CPU (0avgtext+0avgdata 38288maxresident)k
0inputs+105464outputs (0major+1482minor)pagefaults 0swaps
lf4 found 517821 files

---

### Summary

All 3 file finders found the same number of files, a testament to the accuracy
of each. However, only one was the fastest, and that was C-Menu's lf. The
operative word is "was".


| File Finder | Elapsed Time | Files Found |
| ----------- | ------------ | ----------- |
| find        | 0.87 seconds | 517,821     |
| fd          | 0.16 seconds | 517,821     |
| lf4         | 0.08 seconds | 517,821    |


The best laid plans of mice and men often go awry, and so it was with lf4 (RIP).
In testing, it was discovered that lf was dropping files due to a QUEUE_FULL
condition when run on directory trees with many more directories than files. In
the interest of reliability, we decided to make the it fully asynchronous so that it would be impossible to lose files due to queue overruns. As you can see lf5 is very fast, maybe not as fast as lf4, but it has proven to be reliable on the most difficult cases. So, we're ditching lf4 in favor of lf5.

Revised benchmarks for lf5::


| File Finder | Elapsed Time | Files Found |
| ----------- | ------------ | ----------- |
| find        | 0.86 seconds | 518,477     |
| fd          | 0.15 seconds | 518,477     |
| lf5         | 0.11 seconds | 518,477     |


The timings were obtained using the following script:

```bash
#!/bin/bash
# lf_tests.sh
directory="/home/bill"
echo find "$directory"
/bin/time -o time.out find "$directory" | wc -l >find.out 2>/dev/null
grep -v "^Command" time.out
echo "find found "$(cat find.out)" files"
echo
echo fd . -H -I "$directory"
/bin/time -o time.out fd . -H -I "$directory" | wc -l >fd.out 2>/dev/null
grep -v "^Command" time.out
echo "fd found "$(cat fd.out)" files"
echo
echo lf5 -H -T9 "$directory"
/bin/time -o time.out ./lf5 -H -T9 "$directory" | wc -l >lf.out 2>/dev/null
grep -v "^Command" time.out
echo "lf found "$(cat lf.out)" files"
```

The benchmarks between fd and lf5 are too close to call a winner. That's okay
because fd and lf5 are both insanely fast.

## C-Menu Launcher

When you use C-Menu's Example Application Menu, you will notice that most menu selections respond instantaneously with no perceptible delay. It just snaps. That level of optimization is achieved in part by avoiding the overhead and unpredictability of using a shell to execute command lines. C-Menu provides direct execution, which results in start-up times an order of magnitude faster than traditional shell-based menu systems. But, C-Menu has something even faster. You can take C-Menu performance to the next level by letting C-Menu call it's internal functions directly, bypassing the start-up overhead of external executables. Menu, Form, Pick, View, and CKeys are internal functions. In the Example Applications Menu, all except the first command line are internal function calls, which execute in nanoseconds compared to the milliseconds it takes to launch an external executable.

Here's a breakdown of the performance levels you can expect when using C-Menu:

Relative performance:

| Performance level | Description             | Elapsed Time |
| ----------------- | ----------------------- | ------------ |
| Somewhat Slugish  | Shell based execution   | 10-100 ms    |
| Fast              | Direct execution        | 1-10 ms      |
| Instantaneous     | Internal function calls | 0.001 ms     |

At 200 ms response, a user will perceive an application as sluggish. At 20 ms, the user will perceive a smooth and responsive experience. At 1 ms, the user will perceive an instantaneous response. Admittedly, no one really cares whether a program loads in 0.001 ms or 1,000 times slower at 1 ms, but in practical applications iterative processes often take thousands of cycles to complete.

Sometimes it is expedient to use a shell to execute a command line, such as when you want to use shell features like globbing, variable expansion, or complex command pipelines. In those cases, you can explicitly invoke a shell by including "sh -c" or a shell script on the command line.

When designing with C-Menu, you should select a method in the following order:

- C-Menu internals, such as Menu, Form, Pick, and View
- direct execution
- shell

If an internal function call will work, use an internal function call. If not, consider direct execution. Finally, if you need features provided by a shell, use a shell. There is nothing wrong with using a shell when it is appropriate, but you should be aware of the performance implications and use it judiciously.

C-Menu was designed to support internal function calls and direct execution, so it provides the most commonly needed conveniences such as tilde expansion, file location based on the environment, and piped input and output.

For piped input and output with internal function calls and direct execution, C-Menu allows the specification of providers and receivers for pipe I-O. Instead of using I/O redirection on the command line with pipe symbols, C-Menu provides more controllable alternatives such as "-S" for specifying a command to execute as a provider (source) of input to a form, pick, or view, "-R" for specifying a command to receive standard output from a form, pick, or view, and "-c" for specifying a command to execute with the selected item as an argument. These features allow you to create powerful and flexible menu items that can interact with other applications and scripts in a more controlled and efficient manner.

---
# Why RSH?

Here's just one example:

![WHY RSH](../screenshots/rsh_su.png)

This story is true, but the names have been changed to protect the guilty.
The screenshot above illustrates why you use rsh instead of su.

## Part 1 - Su

Scene 1. execute view to open view_engine.c. So far, so good. It opens view_engine.c
   and displays it in your terminal.

Scene 2. Use su to switch to root. You enter your password and it seems as if nothing happened, but something big did just happen. You now have root authority, but there is no indication of the peril to which your system is exposed..

Scene 3. Now, let's repeat the previous command. It doesn't work. That's because it had been opened as "bill" and "root" doesn't have write access. Look at the permissions, ".rw-r-----". Even as root, you can't write to it. View told you what you needed to do. As root, you can delete the file.

Scene 4. You type exit to return to your safe user environment, but did it work? There is no indication to confirm that you have relinquished root privileges. Beads of perspiration form on your forehead as you quickly type "whoami", leaving it to the machine to resolve your identity? (Very distressing indeed.)

## Part 2 - Rsh

Scene 5. Now, let's try it with rsh. This will be a much shorter story. You type xx and press enter. Bam! You know you have root authority because you get a bright red prompt labeled, "root".

Scene 6. Try the command again, and viola: it works. Nothing left to do. Type x to return to your normal user. The prompt changes to green and is labeled with your user name. No need to ask the computer who you are, you know because you use rsh.


```
C-Menu - A User Interface Toolkit
Copyright © Bill Waller 2025, 2026
MIT License
billxwaller@gmail.com
7t5x0xbwlf
```
